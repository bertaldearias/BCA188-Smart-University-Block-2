#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>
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
// SENSOR AND DISPLAY SETTINGS
// =====================================================

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1

#define ADC_MAX_VALUE       4095.0
#define ADC_REFERENCE       3.3
#define VOLTAGE_DIVIDER     2.0

// Keep this at zero until the MQ-137 has been
// calibrated and a suitable raw threshold is known.
#define MQ137_ALERT_RAW_THRESHOLD 0

// =====================================================
// MQTT TOPICS
// =====================================================

const char* TOPIC_TEMPERATURE =
  "bca188/blockb/test/n03/temperature";

const char* TOPIC_HUMIDITY =
  "bca188/blockb/test/n03/humidity";

// The existing /gas topic is reserved for calibrated
// ammonia ppm. Do not publish raw ADC as ppm.
const char* TOPIC_GAS_RAW =
  "bca188/blockb/test/n03/gas/raw";

const char* TOPIC_GAS_VOLTAGE =
  "bca188/blockb/test/n03/gas/voltage";

const char* TOPIC_TEMP_AVERAGE =
  "bca188/blockb/test/n03/temperature/average";

const char* TOPIC_HUMIDITY_AVERAGE =
  "bca188/blockb/test/n03/humidity/average";

const char* TOPIC_GAS_RAW_AVERAGE =
  "bca188/blockb/test/n03/gas/raw/average";

const char* TOPIC_GAS_VOLTAGE_AVERAGE =
  "bca188/blockb/test/n03/gas/voltage/average";

// =====================================================
// OBJECTS
// =====================================================

DHT dht(DHT_PIN, DHT_TYPE);

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

WiFiClientSecure secureClient;
PubSubClient mqtt(secureClient);

// =====================================================
// TIME SETTINGS
// =====================================================

const char* TIME_ZONE = "PHT-8";

const char* NTP_SERVER_1 = "pool.ntp.org";
const char* NTP_SERVER_2 = "time.google.com";

// =====================================================
// HOURLY AVERAGE VARIABLES
// =====================================================

float temperatureTotal = 0;
float humidityTotal = 0;
float gasRawTotal = 0;
float gasVoltageTotal = 0;

int readingCount = 0;

long lastProcessedSlot = -1;

// =====================================================
// CONNECTION STATUS
// =====================================================

unsigned long lastMqttAttempt = 0;
const unsigned long MQTT_RETRY_INTERVAL = 5000;

bool oledReady = false;

// =====================================================
// HELPER: DISPLAY MESSAGE
// =====================================================

void showMessage(const char* line1, const char* line2) {
  if (!oledReady) return;

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);

  display.println(line1);
  display.println();
  display.println(line2);

  display.display();
}

// =====================================================
// WIFI CONNECTION
// =====================================================

void connectToWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.println("Connecting to Wi-Fi...");
  showMessage("Smart Restroom", "Connecting Wi-Fi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long startAttempt = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startAttempt < 20000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println("Wi-Fi connected!");

    Serial.print("ESP32 IP: ");
    Serial.println(WiFi.localIP());

    showMessage("Wi-Fi connected", "Synchronizing time...");
  } else {
    Serial.println();
    Serial.println("Wi-Fi connection failed.");
    showMessage("Wi-Fi failed", "Retrying...");
  }
}

// =====================================================
// TIME SYNCHRONIZATION
// =====================================================

void initializeTime() {
  configTzTime(
    TIME_ZONE,
    NTP_SERVER_1,
    NTP_SERVER_2
  );

  Serial.println("NTP time synchronization requested.");
}

bool getCurrentTime(struct tm* timeInfo) {
  return getLocalTime(timeInfo, 100);
}

// =====================================================
// MQTT CONNECTION
// =====================================================

void connectToMQTT() {
  if (WiFi.status() != WL_CONNECTED) return;
  if (mqtt.connected()) return;

  if (millis() - lastMqttAttempt < MQTT_RETRY_INTERVAL) {
    return;
  }

  lastMqttAttempt = millis();

  Serial.println("Connecting to MQTT broker...");

  if (mqtt.connect(MQTT_CLIENT_ID,
                   MQTT_USERNAME,
                   MQTT_PASSWORD)) {
    Serial.println("MQTT connected!");
    showMessage("MQTT connected", "Monitoring ready");
  } else {
    Serial.print("MQTT connection failed. State: ");
    Serial.println(mqtt.state());
  }
}

// =====================================================
// MQTT PUBLISH HELPER
// =====================================================

void publishValue(const char* topic, float value) {
  if (!mqtt.connected()) return;

  char payload[24];

  dtostrf(value, 0, 2, payload);

  bool success = mqtt.publish(topic, payload, false);

  Serial.print(success ? "Published: " : "Publish failed: ");
  Serial.print(topic);
  Serial.print(" = ");
  Serial.println(payload);
}

// =====================================================
// READ SENSORS
// =====================================================

bool readSensors(float &temperature,
                 float &humidity,
                 int &gasRaw,
                 float &gasVoltage) {

  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 reading failed.");
    return false;
  }

  gasRaw = analogRead(MQ137_PIN);

  float adcVoltage =
    (gasRaw / ADC_MAX_VALUE) * ADC_REFERENCE;

  gasVoltage = adcVoltage * VOLTAGE_DIVIDER;

  return true;
}

// =====================================================
// LED AND BUZZER ALERT
// =====================================================

void updateAlert(int gasRaw) {
  bool gasWarning = false;

  if (MQ137_ALERT_RAW_THRESHOLD > 0) {
    gasWarning =
      gasRaw >= MQ137_ALERT_RAW_THRESHOLD;
  }

  digitalWrite(LED_PIN, gasWarning ? HIGH : LOW);

  if (gasWarning) {
    tone(BUZZER_PIN, 2000);
  } else {
    noTone(BUZZER_PIN);
  }
}

// =====================================================
// OLED SENSOR DISPLAY
// =====================================================

void updateDisplay(float temperature,
                   float humidity,
                   int gasRaw,
                   float gasVoltage,
                   const struct tm &timeInfo) {

  if (!oledReady) return;

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("SMART RESTROOM");

  display.setCursor(0, 12);
  display.print("Time: ");
  display.printf("%02d:%02d:%02d",
                 timeInfo.tm_hour,
                 timeInfo.tm_min,
                 timeInfo.tm_sec);

  display.setCursor(0, 25);
  display.print("Temp: ");
  display.print(temperature, 1);
  display.println(" C");

  display.setCursor(0, 36);
  display.print("Humidity: ");
  display.print(humidity, 1);
  display.println("%");

  display.setCursor(0, 47);
  display.print("Gas ADC: ");
  display.println(gasRaw);

  display.setCursor(0, 57);
  display.print("Gas V: ");
  display.print(gasVoltage, 2);

  display.display();
}

// =====================================================
// PUBLISH HOURLY AVERAGES
// =====================================================

void publishHourlyAverages() {
  Serial.println();
  Serial.println("========== HOURLY AVERAGE ==========");

  Serial.print("Readings collected: ");
  Serial.println(readingCount);

  if (readingCount == 0) {
    Serial.println("No readings available.");
    return;
  }

  float averageTemperature =
    temperatureTotal / readingCount;

  float averageHumidity =
    humidityTotal / readingCount;

  float averageGasRaw =
    gasRawTotal / readingCount;

  float averageGasVoltage =
    gasVoltageTotal / readingCount;

  Serial.print("Average temperature: ");
  Serial.println(averageTemperature, 2);

  Serial.print("Average humidity: ");
  Serial.println(averageHumidity, 2);

  Serial.print("Average gas ADC: ");
  Serial.println(averageGasRaw, 2);

  Serial.print("Average gas voltage: ");
  Serial.println(averageGasVoltage, 2);

  if (mqtt.connected()) {
    publishValue(
      TOPIC_TEMP_AVERAGE,
      averageTemperature
    );

    publishValue(
      TOPIC_HUMIDITY_AVERAGE,
      averageHumidity
    );

    publishValue(
      TOPIC_GAS_RAW_AVERAGE,
      averageGasRaw
    );

    publishValue(
      TOPIC_GAS_VOLTAGE_AVERAGE,
      averageGasVoltage
    );
  } else {
    Serial.println("MQTT offline: average not published.");
  }

  // Reset the hourly totals after processing.
  temperatureTotal = 0;
  humidityTotal = 0;
  gasRawTotal = 0;
  gasVoltageTotal = 0;

  readingCount = 0;

  Serial.println("Hourly totals reset.");
  Serial.println("====================================");
}

// =====================================================
// TAKE ONE SCHEDULED READING
// =====================================================

void takeScheduledReading(const struct tm &timeInfo) {
  float temperature;
  float humidity;
  float gasVoltage;
  int gasRaw;

  Serial.println();
  Serial.println("========== SENSOR READING ==========");

  if (!readSensors(
        temperature,
        humidity,
        gasRaw,
        gasVoltage
      )) {
    Serial.println("Reading skipped because DHT11 failed.");
    return;
  }

  Serial.print("Temperature: ");
  Serial.println(temperature, 2);

  Serial.print("Humidity: ");
  Serial.println(humidity, 2);

  Serial.print("MQ-137 ADC: ");
  Serial.println(gasRaw);

  Serial.print("MQ-137 voltage: ");
  Serial.println(gasVoltage, 2);

  // Publish individual readings.
  publishValue(TOPIC_TEMPERATURE, temperature);
  publishValue(TOPIC_HUMIDITY, humidity);
  publishValue(TOPIC_GAS_RAW, gasRaw);
  publishValue(TOPIC_GAS_VOLTAGE, gasVoltage);

  // Add successful readings to the hourly totals.
  temperatureTotal += temperature;
  humidityTotal += humidity;
  gasRawTotal += gasRaw;
  gasVoltageTotal += gasVoltage;

  readingCount++;

  Serial.print("Hourly reading count: ");
  Serial.println(readingCount);

  updateAlert(gasRaw);

  updateDisplay(
    temperature,
    humidity,
    gasRaw,
    gasVoltage,
    timeInfo
  );

  Serial.println("====================================");
}

// =====================================================
// SCHEDULE: FIXED 10-MINUTE CLOCK INTERVALS
// =====================================================

void checkReadingSchedule() {
  struct tm timeInfo;

  if (!getCurrentTime(&timeInfo)) {
    return;
  }

  // Only run at minutes 00, 10, 20, 30, 40, 50.
  if (timeInfo.tm_min % 10 != 0) {
    return;
  }

  // Unique identifier for each 10-minute time slot.
  time_t now;
  time(&now);

  long currentSlot = (long)(now / 600);

  // Prevent multiple readings during the same slot.
  if (currentSlot == lastProcessedSlot) {
    return;
  }

  lastProcessedSlot = currentSlot;

  // At the beginning of a new hour, publish the
  // previous hour's average BEFORE taking the new
  // hour's first reading.
  if (timeInfo.tm_min == 0) {
    publishHourlyAverages();
  }

  takeScheduledReading(timeInfo);
}

// =====================================================
// SETUP
// =====================================================

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("SMART RESTROOM MONITORING SYSTEM");
  Serial.println("Starting ESP32...");

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);

  analogReadResolution(12);
  analogSetPinAttenuation(
    MQ137_PIN,
    ADC_11db
  );

  dht.begin();

  Wire.begin(OLED_SDA, OLED_SCL);

  oledReady = display.begin(
    SSD1306_SWITCHCAPVCC,
    OLED_ADDRESS
  );

  if (oledReady) {
    showMessage(
      "Smart Restroom",
      "Starting system..."
    );
    Serial.println("OLED initialized.");
  } else {
    Serial.println("OLED initialization failed.");
  }

  // TLS certificate verification is required.
// Temporary TLS configuration for school prototype
  secureClient.setInsecure();

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setBufferSize(512);
  mqtt.setKeepAlive(30);
  mqtt.setSocketTimeout(5);

  connectToWiFi();
  initializeTime();

  Serial.println("Setup complete.");
}

// =====================================================
// MAIN LOOP
// =====================================================

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectToWiFi();
  }

  connectToMQTT();

  if (mqtt.connected()) {
    mqtt.loop();
  }

  checkReadingSchedule();

  delay(100);
}
