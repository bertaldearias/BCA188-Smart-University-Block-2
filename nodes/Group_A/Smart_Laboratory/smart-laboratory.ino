#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>
#include "secrets.h"

// ===============================
// PIN CONFIGURATION
// ===============================
#define MQ2_PIN       34
#define DHT_PIN       4
#define DHT_TYPE      DHT11

#define BUZZER_PIN    25
#define RED_LED       26
#define GREEN_LED     27

// ===============================
// SENSOR THRESHOLDS
// ===============================
#define MQ2_THRESHOLD 1800
#define TEMP_THRESHOLD 50.0

// ===============================
// MQTT CONFIGURATION
// ===============================
const char* mqtt_server = "parcival.tail9482ee.ts.net";
const int mqtt_port = 8443;

// Change this topic prefix to match
// your instructor's MQTT configuration.
const char* topic = "bca188/blockb/test/n01/telemetry";

WiFiClientSecure secureClient;
PubSubClient mqtt(secureClient);

DHT dht(DHT_PIN, DHT_TYPE);

// ===============================
// VARIABLES
// ===============================
unsigned long previousMillis = 0;
const unsigned long interval = 5000;

int gasRaw = 0;
float temperature = 0;
float humidity = 0;

bool smokeDetected = false;
bool highTemperature = false;

// ===============================
// WIFI CONNECTION
// ===============================
void connectWiFi() {

  Serial.print("Connecting to WiFi");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.println(WiFi.localIP());
}

// ===============================
// MQTT CONNECTION
// ===============================
void connectMQTT() {

  while (!mqtt.connected()) {

    Serial.print("Connecting to MQTT...");

    if (mqtt.connect("GroupA_ESP32",
                     MQTT_USERNAME,
                     MQTT_PASSWORD)) {

      Serial.println("Connected!");

    } else {

      Serial.print("Failed. State: ");
      Serial.println(mqtt.state());

      delay(3000);
    }
  }
}

// ===============================
// SENSOR READING
// ===============================
void readSensors() {

  gasRaw = analogRead(MQ2_PIN);

  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT sensor reading failed!");
    return;
  }

  smokeDetected = gasRaw >= MQ2_THRESHOLD;
  highTemperature = temperature >= TEMP_THRESHOLD;
}

// ===============================
// ALERT SYSTEM
// ===============================
void updateAlerts() {

  if (smokeDetected || highTemperature) {

    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER_PIN, HIGH);

  } else {

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
  }
}

// ===============================
// SERIAL MONITOR
// ===============================
void printReadings() {

  Serial.println("\n========== GROUP A ==========");

  Serial.print("MQ-2 Raw Value: ");
  Serial.println(gasRaw);

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Smoke Status: ");
  Serial.println(smokeDetected ? "DETECTED" : "NORMAL");

  Serial.print("Temperature Status: ");
  Serial.println(highTemperature ? "HIGH" : "NORMAL");

  Serial.println("=============================");
}

// ===============================
// MQTT PUBLISH
// ===============================
void publishReadings() {

  char payload[300];

  snprintf(payload, sizeof(payload),
    "{"
      "\"node\":\"n01\","
      "\"gas_raw\":%d,"
      "\"smoke_status\":\"%s\","
      "\"temperature\":%.2f,"
      "\"humidity\":%.2f,"
      "\"temperature_status\":\"%s\","
      "\"alert\":%s"
    "}",
    gasRaw,
    smokeDetected ? "DETECTED" : "NORMAL",
    temperature,
    humidity,
    highTemperature ? "HIGH" : "NORMAL",
    (smokeDetected || highTemperature) ? "true" : "false"
  );

  if (mqtt.publish(topic, payload)) {
    Serial.println("MQTT Published:");
    Serial.println(payload);
  } else {
    Serial.println("MQTT Publish Failed!");
  }
}

// ===============================
// SETUP
// ===============================
void setup() {

  Serial.begin(115200);

  pinMode(MQ2_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);

  analogReadResolution(12);

  dht.begin();

  connectWiFi();

  // TEMPORARY TESTING ONLY:
  // Disables TLS certificate verification.
  secureClient.setInsecure();

  mqtt.setServer(mqtt_server, mqtt_port);

  Serial.println("Group A Monitoring Started!");
}

// ===============================
// MAIN LOOP
// ===============================
void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  if (!mqtt.connected()) {
    connectMQTT();
  }

  mqtt.loop();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    readSensors();

    if (isnan(temperature) || isnan(humidity)) {
      return;
    }

    updateAlerts();
    printReadings();
    publishReadings();
  }
}
