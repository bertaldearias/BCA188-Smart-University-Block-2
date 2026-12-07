
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <Wire.h>
#include <Adafruit_SHT31.h>
#include <BH1750.h>
#include <PubSubClient.h>

#include "secrets.h"

// ==========================================
// 1. MQTT BROKER CONFIGURATION
// ==========================================

const char* MQTT_SERVER = "parcival.tail9482ee.ts.net";
const int MQTT_PORT = 8443;

// ==========================================
// 2. MQTT TOPICS - NODE N04
// ==========================================

const char* TOPIC_LIGHT =
  "bca188/blockb/test/n04/light";

const char* TOPIC_TEMPERATURE =
  "bca188/blockb/test/n04/temperature";

const char* TOPIC_HUMIDITY =
  "bca188/blockb/test/n04/humidity";

// ==========================================
// 3. I2C PIN CONFIGURATION
// ==========================================

#define SDA_PIN 21
#define SCL_PIN 22

// ==========================================
// 4. SENSOR OBJECTS
// ==========================================

Adafruit_SHT31 sht31 = Adafruit_SHT31();
BH1750 lightMeter;

// ==========================================
// 5. NETWORK CLIENTS
// ==========================================

WiFiClientSecure secureClient;
PubSubClient mqttClient(secureClient);

// ==========================================
// 6. TIMING CONFIGURATION
// ==========================================

unsigned long previousPublish = 0;
unsigned long previousMQTTAttempt = 0;

const unsigned long PUBLISH_INTERVAL = 5000;
const unsigned long MQTT_RETRY_INTERVAL = 5000;

// ==========================================
// 7. WIFI CONNECTION
// ==========================================

void connectWiFi() {

  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.println();
  Serial.println("Connecting to WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
    Serial.print(".");

  }

  Serial.println();
  Serial.println("WiFi connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

}

// ==========================================
// 8. MQTT CONNECTION
// ==========================================

void connectMQTT() {

  if (mqttClient.connected()) {
    return;
  }

  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  Serial.println("Connecting to Block B MQTT Broker...");

  String clientID = "ESP32-N04-";

  clientID += String((uint32_t)ESP.getEfuseMac(), HEX);

  if (mqttClient.connect(
        clientID.c_str(),
        MQTT_USERNAME,
        MQTT_PASSWORD
      )) {

    Serial.println("MQTT connected successfully!");

  } else {

    Serial.print("MQTT connection failed. State: ");
    Serial.println(mqttClient.state());

  }

}

// ==========================================
// 9. READ SHT31
// ==========================================

void readSHT31(float &temperature, float &humidity) {

  temperature = sht31.readTemperature();
  humidity = sht31.readHumidity();

}

// ==========================================
// 10. READ BH1750
// ==========================================

float readBH1750() {

  return lightMeter.readLightLevel();

}

// ==========================================
// 11. PUBLISH SENSOR DATA
// ==========================================

void publishSensorData() {

  if (!mqttClient.connected()) {
    return;
  }

  // Read sensor values
  float temperature;
  float humidity;

  readSHT31(temperature, humidity);

  float light = readBH1750();

  Serial.println();
  Serial.println("======================================");
  Serial.println(" SMART CAMPUS WEATHER MONITORING");
  Serial.println(" GROUP 6 - NODE N04");
  Serial.println("======================================");

  // --------------------------------------
  // TEMPERATURE
  // --------------------------------------

  if (!isnan(temperature)) {

    Serial.print("Temperature: ");
    Serial.print(temperature, 2);
    Serial.println(" °C");

    char payload[20];

    snprintf(payload, sizeof(payload), "%.2f", temperature);

    if (mqttClient.publish(TOPIC_TEMPERATURE, payload)) {
      Serial.println("Temperature published successfully!");
    } else {
      Serial.println("Temperature publishing failed!");
    }

  } else {

    Serial.println("Temperature reading error!");

  }

  // --------------------------------------
  // RELATIVE HUMIDITY
  // --------------------------------------

  if (!isnan(humidity)) {

    Serial.print("Relative Humidity: ");
    Serial.print(humidity, 2);
    Serial.println(" %");

    char payload[20];

    snprintf(payload, sizeof(payload), "%.2f", humidity);

    if (mqttClient.publish(TOPIC_HUMIDITY, payload)) {
      Serial.println("Humidity published successfully!");
    } else {
      Serial.println("Humidity publishing failed!");
    }

  } else {

    Serial.println("Humidity reading error!");

  }

  // --------------------------------------
  // LIGHT INTENSITY
  // --------------------------------------

  if (light >= 0) {

    Serial.print("Light Intensity: ");
    Serial.print(light, 2);
    Serial.println(" lux");

    char payload[20];

    snprintf(payload, sizeof(payload), "%.2f", light);

    if (mqttClient.publish(TOPIC_LIGHT, payload)) {
      Serial.println("Light intensity published successfully!");
    } else {
      Serial.println("Light publishing failed!");
    }

  } else {

    Serial.println("Light intensity reading error!");

  }

  Serial.println("======================================");

}

// ==========================================
// 12. SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("======================================");
  Serial.println(" SMART CAMPUS WEATHER MONITORING");
  Serial.println(" GROUP 6 - BLOCK B");
  Serial.println(" ESP32 NODE N04");
  Serial.println("======================================");

  // Initialize I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  // --------------------------------------
  // Initialize SHT31
  // --------------------------------------

  Serial.println();
  Serial.println("Initializing SHT31...");

  if (!sht31.begin(0x44)) {

    Serial.println("ERROR: SHT31 not detected!");

    while (true) {
      delay(1000);
    }

  }

  Serial.println("SHT31 initialized successfully!");

  // --------------------------------------
  // Initialize BH1750
  // --------------------------------------

  Serial.println();
  Serial.println("Initializing BH1750...");

  if (!lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {

    Serial.println("ERROR: BH1750 not detected!");

    while (true) {
      delay(1000);
    }

  }

  Serial.println("BH1750 initialized successfully!");

  // --------------------------------------
  // Connect WiFi
  // --------------------------------------

  connectWiFi();

  // --------------------------------------
  // MQTT TLS CONFIGURATION
  // --------------------------------------

  // Temporary testing configuration.
  // Certificate validation is disabled.
  // Use the broker CA certificate for
  // verified TLS connections.

  secureClient.setInsecure();

  mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  mqttClient.setKeepAlive(60);
  mqttClient.setSocketTimeout(10);

  // Initial MQTT connection
  connectMQTT();

  Serial.println();
  Serial.println("System initialization complete!");

}

// ==========================================
// 13. MAIN LOOP
// ==========================================

void loop() {

  // Check WiFi connection
  if (WiFi.status() != WL_CONNECTED) {

    connectWiFi();

  }

  // Maintain MQTT connection
  if (!mqttClient.connected()) {

    unsigned long currentMillis = millis();

    if (currentMillis - previousMQTTAttempt >= MQTT_RETRY_INTERVAL) {

      previousMQTTAttempt = currentMillis;

      connectMQTT();

    }

  } else {

    mqttClient.loop();

  }

  // Publish sensor readings every 5 seconds
  unsigned long currentMillis = millis();

  if (currentMillis - previousPublish >= PUBLISH_INTERVAL) {

    previousPublish = currentMillis;

    publishSensorData();

  }

}

