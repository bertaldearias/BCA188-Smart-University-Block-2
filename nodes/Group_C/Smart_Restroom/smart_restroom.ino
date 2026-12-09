
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>
#include <math.h>
#include "secrets.h"

// =====================================================
// PIN ASSIGNMENTS
// =====================================================

#define DHT_PIN       4
#define DHT_TYPE      DHT11
#define MQ137_PIN     34
#define BUZZER_PIN    25
#define LED_PIN       26

#define OLED_SDA      21
#define OLED_SCL      22
#define OLED_ADDRESS  0x3C

// =====================================================
// AMMONIA ALERT SETTINGS
// =====================================================

// Keep false until the MQ-137 has been calibrated
// and its ppm conversion has been validated.
#define MQ137_CALIBRATED false

#define MQ137_ALERT_THRESHOLD_PPM 25.0

// =====================================================
// SAMPLING SETTINGS
// =====================================================

const unsigned long READING_INTERVAL_MS = 60000UL;
const unsigned long AVERAGING_INTERVAL_MS = 600000UL;
const unsigned long MQTT_RECONNECT_INTERVAL_MS = 10000UL;
const unsigned long WIFI_RECONNECT_INTERVAL_MS = 10000UL;

// =====================================================
// TIME SETTINGS
// =====================================================

const char* TIME_ZONE = "PHT-8";
const char* NTP_SERVER_1 = "pool.ntp.org";
const char* NTP_SERVER_2 = "time.google.com";

// =====================================================
// MQTT TOPICS
// =====================================================

const char* TOPIC_TEMPERATURE =
  "bca188/blockb/test/n03/temperature";

const char* TOPIC_HUMIDITY =
  "bca188/blockb/test/n03/humidity";

const char* TOPIC_GAS_RAW =
  "bca188/blockb/test/n03/gas/raw";

const char* TOPIC_TEMP_AVERAGE =
  "bca188/blockb/test/n03/temperature/average";

const char* TOPIC_HUMIDITY_AVERAGE =
  "bca188/blockb/test/n03/humidity/average";

const char* TOPIC_GAS_RAW_AVERAGE =
  "bca188/blockb/test/n03/gas/raw/average";

// =====================================================
// OBJECTS
// =====================================================

WiFiClientSecure secureClient;
PubSubClient mqttClient(secureClient);

DHT dht(DHT_PIN, DHT_TYPE);

Adafruit_SSD1306 display(
  128,
  64,
  &Wire,
  -1
);

// =====================================================
// GLOBAL VARIABLES
// =====================================================

unsigned long lastMqttReconnectAttempt = 0;
unsigned long lastWifiReconnectAttempt = 0;

unsigned long lastReadingTime = 0;
unsigned long lastAverageTime = 0;

bool samplingStarted = false;
bool immediateReadingPending = false;

// 10-minute accumulators
float temperatureTotal = 0;
float humidityTotal = 0;
float gasRawTotal = 0;

int readingCount = 0;

// Current sensor values
float currentTemperature = 0;
float currentHumidity = 0;
int currentGasRaw = 0;

// =====================================================
// WIFI CONNECTION
// =====================================================

bool connectToWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }

  Serial.println("Connecting to Wi-Fi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long startAttempt = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startAttempt < 20000UL) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println("Wi-Fi connected!");

    Serial.print("ESP32 IP: ");
    Serial.println(WiFi.localIP());

    return true;
  }

  Serial.println();
  Serial.println("Wi-Fi connection failed.");

  return false;
}

// =====================================================
// MQTT CONNECTION
// =====================================================

bool connectToMQTT() {
  if (mqttClient.connected()) {
    return true;
  }

  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }

  Serial.println("Connecting to MQTT broker...");

  if (mqttClient.connect(
        MQTT_CLIENT_ID,
        MQTT_USERNAME,
        MQTT_PASSWORD
      )) {

    Serial.println("MQTT connected!");

    immediateReadingPending = true;

    return true;

  } else {
    Serial.print("MQTT connection failed. State: ");
    Serial.println(mqttClient.state());

    return false;
  }
}

// =====================================================
// TIME INITIALIZATION
// =====================================================

void initializeTime() {
  Serial.println("NTP time synchronization requested.");

  configTzTime(
    TIME_ZONE,
    NTP_SERVER_1,
    NTP_SERVER_2
  );
}

// =====================================================
// MQTT PUBLISH FUNCTION
// =====================================================

bool publishValue(const char* topic, float value) {
  if (!mqttClient.connected()) {
    return false;
  }

  char payload[24];

  snprintf(
    payload,
    sizeof(payload),
    "%.2f",
    value
  );

  bool success = mqttClient.publish(topic, payload);

  if (success) {
    Serial.print("Published: ");
    Serial.print(topic);
    Serial.print(" = ");
    Serial.println(payload);
  } else {
    Serial.print("Publish failed: ");
    Serial.println(topic);
  }

  return success;
}

// =====================================================
// AMMONIA PPM CONVERSION
// =====================================================

// PPM is unavailable until the MQ-137 is calibrated.
// Raw ADC readings alone cannot establish an accurate
// ammonia concentration.

float calculateAmmoniaPPM(int gasRaw) {
  if (!MQ137_CALIBRATED) {
    return NAN;
  }

  // Add the validated calibration formula here
  // after determining the sensor's Ro and response curve.
  return NAN;
}

// =====================================================
// SENSOR READING
// =====================================================

bool readSensors() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 reading failed.");
    return false;
  }

  int gasRaw = analogRead(MQ137_PIN);

  currentTemperature = temperature;
  currentHumidity = humidity;
  currentGasRaw = gasRaw;

  return true;
}

// =====================================================
// ALERT OUTPUT SELF-TEST
// =====================================================

void testAlertOutputs() {
  Serial.println("Testing warning LED and buzzer...");

  digitalWrite(LED_PIN, HIGH);
  tone(BUZZER_PIN, 2000);

  delay(1000);

  noTone(BUZZER_PIN);
  digitalWrite(LED_PIN, LOW);

  Serial.println("Alert output test completed.");
}

// =====================================================
// AMMONIA ALERT SYSTEM
// =====================================================

void updateAlert(float ammoniaPPM) {
  if (!MQ137_CALIBRATED || isnan(ammoniaPPM)) {
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);

    return;
  }

  bool gasWarning =
    ammoniaPPM >= MQ137_ALERT_THRESHOLD_PPM;

  digitalWrite(
    LED_PIN,
    gasWarning ? HIGH : LOW
  );

  if (gasWarning) {
    tone(BUZZER_PIN, 2000);

    Serial.println("WARNING: AMMONIA THRESHOLD REACHED!");
  } else {
    noTone(BUZZER_PIN);
  }
}

// =====================================================
// OLED DISPLAY
// =====================================================

void updateDisplay() {
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("SMART RESTROOM");

  display.println("----------------");

  display.print("Temp: ");
  display.print(currentTemperature, 1);
  display.println(" C");

  display.print("Humidity: ");
  display.print(currentHumidity, 1);
  display.println(" %");

  display.print("MQ137 ADC: ");
  display.println(currentGasRaw);

  display.print("NH3: ");

  if (MQ137_CALIBRATED) {
    display.println("Calibrated");
  } else {
    display.println("Not calibrated");
  }

  display.display();
}

// =====================================================
// TAKE AND PUBLISH SENSOR READING
// =====================================================

void takeScheduledReading() {
  Serial.println();
  Serial.println("========== SENSOR READING ==========");

  if (!readSensors()) {
    Serial.println("Invalid sensor reading. Skipping.");
    return;
  }

  Serial.print("Temperature: ");
  Serial.println(currentTemperature, 2);

  Serial.print("Humidity: ");
  Serial.println(currentHumidity, 2);

  Serial.print("MQ-137 ADC: ");
  Serial.println(currentGasRaw);

  float ammoniaPPM = calculateAmmoniaPPM(currentGasRaw);

  if (isnan(ammoniaPPM)) {
    Serial.println("Ammonia ppm: Not available (calibration required)");
  } else {
    Serial.print("Ammonia ppm: ");
    Serial.println(ammoniaPPM, 2);
  }

  // Publish current readings.
  if (mqttClient.connected()) {
    publishValue(
      TOPIC_TEMPERATURE,
      currentTemperature
    );

    publishValue(
      TOPIC_HUMIDITY,
      currentHumidity
    );

    publishValue(
      TOPIC_GAS_RAW,
      currentGasRaw
    );
  } else {
    Serial.println("MQTT offline. Reading retained locally for averaging.");
  }

  // Add readings to the 10-minute accumulators.
  temperatureTotal += currentTemperature;
  humidityTotal += currentHumidity;
  gasRawTotal += currentGasRaw;

  readingCount++;

  Serial.print("10-minute reading count: ");
  Serial.println(readingCount);

  updateAlert(ammoniaPPM);
  updateDisplay();
}

// =====================================================
// PUBLISH 10-MINUTE AVERAGES
// =====================================================

void publishTenMinuteAverages() {
  if (readingCount == 0) {
    Serial.println("No valid readings for this averaging period.");
    return;
  }

  if (!mqttClient.connected()) {
    Serial.println("MQTT offline. Keeping averages for retry.");
    return;
  }

  float averageTemperature =
    temperatureTotal / readingCount;

  float averageHumidity =
    humidityTotal / readingCount;

  float averageGasRaw =
    gasRawTotal / readingCount;

  Serial.println();
  Serial.println("========== 10-MINUTE AVERAGES ==========");

  Serial.print("Number of readings: ");
  Serial.println(readingCount);

  Serial.print("Average temperature: ");
  Serial.println(averageTemperature, 2);

  Serial.print("Average humidity: ");
  Serial.println(averageHumidity, 2);

  Serial.print("Average MQ-137 ADC: ");
  Serial.println(averageGasRaw, 2);

  bool success = true;

  success &= publishValue(
    TOPIC_TEMP_AVERAGE,
    averageTemperature
  );

  success &= publishValue(
    TOPIC_HUMIDITY_AVERAGE,
    averageHumidity
  );

  success &= publishValue(
    TOPIC_GAS_RAW_AVERAGE,
    averageGasRaw
  );

  if (success) {
    Serial.println("10-minute averages published successfully.");

    temperatureTotal = 0;
    humidityTotal = 0;
    gasRawTotal = 0;

    readingCount = 0;
  } else {
    Serial.println("Some averages failed to publish. Keeping accumulated data.");
  }
}

// =====================================================
// SAMPLING AND AVERAGING SCHEDULE
// =====================================================

void checkReadingSchedule() {
  unsigned long currentTime = millis();

  // First successful MQTT connection:
  // immediately take the first sensor reading.
  if (immediateReadingPending && mqttClient.connected()) {
    Serial.println("Taking immediate sensor reading...");

    takeScheduledReading();

    lastReadingTime = currentTime;
    lastAverageTime = currentTime;

    immediateReadingPending = false;
    samplingStarted = true;

    return;
  }

  if (!samplingStarted) {
    return;
  }

  // Check averaging before sampling.
  if (currentTime - lastAverageTime >= AVERAGING_INTERVAL_MS) {
    lastAverageTime += AVERAGING_INTERVAL_MS;

    publishTenMinuteAverages();
  }

  // Take one reading every minute.
  if (currentTime - lastReadingTime >= READING_INTERVAL_MS) {
    lastReadingTime += READING_INTERVAL_MS;

    takeScheduledReading();
  }
}

// =====================================================
// SETUP
// =====================================================

void setup() {
  Serial.begin(115200);

  Serial.println();
  Serial.println("====================================");
  Serial.println("SMART RESTROOM MONITORING SYSTEM");
  Serial.println("Group 5 - Node 03");
  Serial.println("====================================");

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  testAlertOutputs();

  // Configure MQ-137 ADC.
  analogReadResolution(12);

  analogSetPinAttenuation(
    MQ137_PIN,
    ADC_11db
  );

  // Initialize DHT11.
  dht.begin();

  // Initialize OLED.
  Wire.begin(OLED_SDA, OLED_SCL);

  if (display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {

    Serial.println("OLED initialized.");

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);

    display.println("SMART RESTROOM");
    display.println("Starting ESP32...");

    display.display();

  } else {
    Serial.println("OLED initialization failed.");
  }

  // TLS encryption is enabled, but the broker
  // certificate is not verified by setInsecure().
  secureClient.setInsecure();

  // Configure MQTT.
  mqttClient.setServer(
    MQTT_HOST,
    MQTT_PORT
  );

  mqttClient.setKeepAlive(30);
  mqttClient.setSocketTimeout(5);
  mqttClient.setBufferSize(512);

  // Connect to Wi-Fi.
  if (connectToWiFi()) {
    initializeTime();
  }

  Serial.println("Setup complete.");
}

// =====================================================
// MAIN LOOP
// =====================================================

void loop() {
  // Maintain Wi-Fi connection.
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastWifiReconnectAttempt >=
        WIFI_RECONNECT_INTERVAL_MS) {

      lastWifiReconnectAttempt = millis();

      connectToWiFi();
    }

    delay(100);
    return;
  }

  // Maintain MQTT connection.
  if (!mqttClient.connected()) {
    if (millis() - lastMqttReconnectAttempt >=
        MQTT_RECONNECT_INTERVAL_MS) {

      lastMqttReconnectAttempt = millis();

      connectToMQTT();
    }
  } else {
    mqttClient.loop();
  }

  checkReadingSchedule();

  delay(100);
}
