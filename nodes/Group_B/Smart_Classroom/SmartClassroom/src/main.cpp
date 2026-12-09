#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SensirionI2cScd4x.h>

// =====================================
// WIFI CREDENTIALS
// =====================================

const char* WIFI_SSID = "MARIEJUNEJUNE";
const char* WIFI_PASSWORD = "123456789000";

// =====================================
// MQTT CREDENTIALS
// =====================================

const char* MQTT_SERVER = "parcival.tail9482ee.ts.net";
const int MQTT_PORT = 8443;

const char* MQTT_USERNAME = "blockb";
const char* MQTT_PASSWORD = "eGrTDJ";
const char* MQTT_CLIENT_ID = "SmartClassroom-no2";

// =====================================
// MQTT TOPICS
// =====================================

#define TOPIC_TEMP  "bca188/blockb/test/n02/temperature"
#define TOPIC_HUM   "bca188/blockb/test/n02/humidity"
#define TOPIC_CO2   "bca188/blockb/test/n02/co2"
#define TOPIC_MQ2   "bca188/blockb/test/n02/mq2"
#define TOPIC_ALERT "bca188/blockb/test/n02/alert"

// =====================================
// PIN CONFIGURATION
// =====================================

#define DHT_PIN 5
#define DHT_TYPE DHT11

#define MQ2_PIN 4
#define LED_PIN 6

#define OLED_SDA 8
#define OLED_SCL 9
#define OLED_ADDRESS 0x3C

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// =====================================
// ALERT THRESHOLDS AND INTERVALS
// =====================================

#define CO2_ALERT 1000
#define MQ2_ALERT 2500

#define DHT_INTERVAL 2500UL
#define MQ2_INTERVAL 1000UL
#define OLED_INTERVAL 60000UL
#define MQTT_INTERVAL 60000UL
#define RECONNECT_INTERVAL 5000UL

// =====================================
// SENSOR OBJECTS
// =====================================

DHT dht(DHT_PIN, DHT_TYPE);

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

SensirionI2cScd4x scd4x;

WiFiClientSecure wifiClient;
PubSubClient mqtt(wifiClient);

// =====================================
// SENSOR VARIABLES
// =====================================

float temperature = NAN;
float humidity = NAN;

uint16_t co2 = 0;
uint16_t mq2Value = 0;

bool dhtOK = false;
bool scdOK = false;
bool alert = false;
bool oledOK = false;

unsigned long lastDHT = 0;
unsigned long lastMQ2 = 0;
unsigned long lastOLED = 0;
unsigned long lastMQTT = 0;
unsigned long lastWiFiAttempt = 0;
unsigned long lastMQTTAttempt = 0;

// =====================================
// WIFI CONNECTION
// =====================================

void connectWiFi() {

  Serial.println("Connecting to WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  lastWiFiAttempt = millis();
}

// =====================================
// MQTT CONNECTION
// =====================================

void connectMQTT() {

  if (WiFi.status() != WL_CONNECTED)
    return;

  Serial.println("WiFi CONNECTED!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  Serial.println("Connecting to MQTT...");

  bool connected = mqtt.connect(
    MQTT_CLIENT_ID,
    MQTT_USERNAME,
    MQTT_PASSWORD
  );

  if (connected) {

    Serial.println("MQTT CONNECTED!");

  } else {

    Serial.print("MQTT FAILED: ");
    Serial.println(mqtt.state());
  }
}

// =====================================
// PUBLISH MQTT DATA
// =====================================

void publishMQTT() {

  if (!mqtt.connected())
    return;

  char payload[32];
  bool success = true;

  if (dhtOK) {

    snprintf(payload, sizeof(payload),
             "%.1f", temperature);

    success &= mqtt.publish(
      TOPIC_TEMP, payload, true
    );

    snprintf(payload, sizeof(payload),
             "%.1f", humidity);

    success &= mqtt.publish(
      TOPIC_HUM, payload, true
    );
  }

  if (co2 != 0) {

    snprintf(payload, sizeof(payload),
             "%u", co2);

    success &= mqtt.publish(
      TOPIC_CO2, payload, true
    );
  }

  snprintf(payload, sizeof(payload),
           "%u", mq2Value);

  success &= mqtt.publish(
    TOPIC_MQ2, payload, true
  );

  success &= mqtt.publish(
    TOPIC_ALERT,
    alert ? "ON" : "OFF",
    true
  );

  if (success) {

    Serial.println("MQTT DATA PUBLISHED!");

  } else {

    Serial.println("MQTT PUBLISH FAILED!");
  }
}

// =====================================
// OLED DISPLAY
// =====================================

void updateOLED() {

  if (!oledOK)
    return;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);

  display.println("SMART CLASSROOM");

  display.drawLine(
    0, 11, 128, 11, SSD1306_WHITE
  );

  display.setCursor(0, 15);

  if (dhtOK) {

    display.print("Temp: ");
    display.print(temperature, 1);
    display.println(" C");

    display.print("Humidity: ");
    display.print(humidity, 1);
    display.println(" %");

  } else {

    display.println("DHT11: ERROR");
    display.println("Humidity: --");
  }

  display.print("CO2: ");

  if (co2 != 0) {

    display.print(co2);
    display.println(" ppm");

  } else {

    display.println("Waiting...");
  }

  display.print("MQ2 Raw: ");
  display.println(mq2Value);

  display.drawLine(
    0, 53, 128, 53, SSD1306_WHITE
  );

  display.setCursor(0, 56);

  if (alert) {

    display.println("WARNING: CHECK AIR!");

  } else {

    display.println("STATUS: MONITORING");
  }

  display.display();
}

// =====================================
// SERIAL MONITOR
// =====================================

void printReadings() {

  Serial.println();
  Serial.println("========================");
  Serial.println("SMART CLASSROOM READINGS");
  Serial.println("========================");

  if (dhtOK) {

    Serial.print("Temperature: ");
    Serial.print(temperature, 1);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity, 1);
    Serial.println(" %");

  } else {

    Serial.println("DHT11: ERROR");
  }

  Serial.print("CO2: ");

  if (co2 != 0) {

    Serial.print(co2);
    Serial.println(" ppm");

  } else {

    Serial.println("Waiting...");
  }

  Serial.print("MQ2 Raw: ");
  Serial.println(mq2Value);

  Serial.print("Alert: ");
  Serial.println(alert ? "YES" : "NO");

  Serial.print("WiFi: ");
  Serial.println(
    WiFi.status() == WL_CONNECTED
    ? "CONNECTED" : "DISCONNECTED"
  );

  Serial.print("MQTT: ");
  Serial.println(
    mqtt.connected()
    ? "CONNECTED" : "DISCONNECTED"
  );

  Serial.println("========================");
}

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("SMART CLASSROOM SYSTEM");
  Serial.println("Initializing sensors...");

  // LED ALERT INITIALIZATION

 pinMode(LED_PIN, OUTPUT);
digitalWrite(LED_PIN, LOW);

  // MQ2 ADC

  analogReadResolution(12);
  analogSetPinAttenuation(MQ2_PIN, ADC_11db);

  // DHT11

  dht.begin();

  // I2C

  Wire.begin(OLED_SDA, OLED_SCL);

  // OLED INITIALIZATION

  oledOK = display.begin(
    SSD1306_SWITCHCAPVCC,
    OLED_ADDRESS
  );

  if (oledOK) {

    display.ssd1306_command(SSD1306_DISPLAYON);

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);

    display.println("SMART CLASSROOM");
    display.println();
    display.println("Initializing...");
    display.display();

    Serial.println("OLED READY!");

  } else {

    Serial.println("OLED NOT DETECTED!");
  }

  // SCD40 INITIALIZATION

  scd4x.begin(Wire, 0x62);

  delay(100);

  scd4x.stopPeriodicMeasurement();

  delay(500);

  uint16_t error =
    scd4x.startPeriodicMeasurement();

  if (error == 0) {

    scdOK = true;
    Serial.println("SCD40 STARTED!");

  } else {

    Serial.print("SCD40 START ERROR: ");
    Serial.println(error);
  }

  // WIFI INITIALIZATION

  connectWiFi();

  // MQTT TLS CONFIGURATION
  // Temporary testing without certificate verification

  wifiClient.setInsecure();
  wifiClient.setHandshakeTimeout(15);

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setKeepAlive(60);
  mqtt.setSocketTimeout(15);

  Serial.println("INITIALIZATION COMPLETE!");
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  unsigned long now = millis();

  // DHT11 READING

  if (now - lastDHT >= DHT_INTERVAL) {

    lastDHT = now;

    humidity = dht.readHumidity();
    temperature = dht.readTemperature();

    dhtOK = !isnan(humidity) &&
            !isnan(temperature);
  }

  // MQ2 READING

  if (now - lastMQ2 >= MQ2_INTERVAL) {

    lastMQ2 = now;
    mq2Value = analogRead(MQ2_PIN);
  }

  // SCD40 READING

  if (scdOK) {

    bool dataReady = false;

    uint16_t error =
      scd4x.getDataReadyStatus(dataReady);

    if (error == 0 && dataReady) {

      uint16_t newCO2 = 0;

      float newTemperature = 0;
      float newHumidity = 0;

      error = scd4x.readMeasurement(
        newCO2,
        newTemperature,
        newHumidity
      );

      if (error == 0 && newCO2 != 0) {

        co2 = newCO2;

      } else if (error != 0) {

        Serial.print("SCD40 READ ERROR: ");
        Serial.println(error);
      }
    }
  }

  // ALERT CONDITIONS

bool co2Alert =
  (co2 >= CO2_ALERT && co2 != 0);

bool mq2Alert =
  (mq2Value >= MQ2_ALERT);

bool previousAlert = alert;

alert = co2Alert || mq2Alert;

digitalWrite(
  LED_PIN,
  alert ? HIGH : LOW
);

  // WIFI RECONNECTION

  if (WiFi.status() != WL_CONNECTED) {

    if (now - lastWiFiAttempt >=
        RECONNECT_INTERVAL) {

      lastWiFiAttempt = now;

      WiFi.reconnect();

      Serial.println("Reconnecting WiFi...");
    }

  } else {

    // MQTT RECONNECTION

    if (!mqtt.connected()) {

      if (now - lastMQTTAttempt >=
          RECONNECT_INTERVAL) {

        connectMQTT();

        lastMQTTAttempt = millis();
      }
    }

    if (mqtt.connected()) {

      mqtt.loop();
    }
  }

  // IMMEDIATE ALERT UPDATE

  if (alert != previousAlert) {

    updateOLED();

    if (mqtt.connected()) {

      mqtt.publish(
        TOPIC_ALERT,
        alert ? "ON" : "OFF",
        true
      );
    }
  }

  // REFRESH CURRENT TIME

  now = millis();

  // OLED AND SERIAL UPDATE EVERY 60 SECONDS

  if (now - lastOLED >= OLED_INTERVAL) {

    lastOLED = now;

    updateOLED();
    printReadings();
  }

  // MQTT PUBLISH EVERY 60 SECONDS

  if (mqtt.connected() &&
      now - lastMQTT >= MQTT_INTERVAL) {

    lastMQTT = now;

    publishMQTT();
  }

  delay(50);
}