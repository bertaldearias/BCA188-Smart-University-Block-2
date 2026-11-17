
#include <WiFi.h>
#include <PubSubClient.h>
#include "secrets.h"

// ========================================
// SMART CCS - BLOCK 2 MQTT TEST NODE
// ========================================

// Unique MQTT client ID
const char* CLIENT_ID = "block2-n16-test";

// IMPORTANT:
// Replace these with the approved MQTT topics
// provided by your instructor.
const char* DATA_TOPIC =
  "REPLACE_WITH_APPROVED_DATA_TOPIC";

const char* STATUS_TOPIC =
  "REPLACE_WITH_APPROVED_STATUS_TOPIC";

// ========================================
// TIMING
// ========================================

const unsigned long WIFI_RETRY_MS = 5000;
const unsigned long MQTT_RETRY_MS = 5000;
const unsigned long PUBLISH_INTERVAL_MS = 60000;

unsigned long lastWiFiAttempt = 0;
unsigned long lastMQTTAttempt = 0;
unsigned long lastPublish = 0;

bool wifiStarted = false;
bool topicsConfigured = false;

// ========================================
// MQTT CLIENT
// ========================================

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

// ========================================
// WIFI CONNECTION
// ========================================

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  unsigned long now = millis();

  if (!wifiStarted ||
      now - lastWiFiAttempt >= WIFI_RETRY_MS) {

    lastWiFiAttempt = now;
    wifiStarted = true;

    Serial.println("[WiFi] Connecting...");
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  }
}

// ========================================
// MQTT CONNECTION
// ========================================

void connectMQTT() {
  if (!topicsConfigured ||
      WiFi.status() != WL_CONNECTED ||
      mqtt.connected()) {
    return;
  }

  unsigned long now = millis();

  if (lastMQTTAttempt != 0 &&
      now - lastMQTTAttempt < MQTT_RETRY_MS) {
    return;
  }

  lastMQTTAttempt = now;

  Serial.println("[MQTT] Connecting...");

  bool connected = mqtt.connect(
    CLIENT_ID,
    MQTT_USERNAME,
    MQTT_PASSWORD,
    STATUS_TOPIC,
    1,
    true,
    "offline"
  );

  if (connected) {
    Serial.println("[MQTT] Connected!");

    // Retained online status
    mqtt.publish(
      STATUS_TOPIC,
      "online",
      true
    );

    // Publish initial reading immediately
    lastPublish = millis() - PUBLISH_INTERVAL_MS;

  } else {
    Serial.print("[MQTT] Connection failed. State: ");
    Serial.println(mqtt.state());
  }
}

// ========================================
// PUBLISH TEST SENSOR DATA
// ========================================

void publishSensorData() {
  if (!mqtt.connected()) {
    return;
  }

  // Demonstration values only
  float temperature = 28.5;
  float humidity = 75.0;

  char payload[160];

  snprintf(
    payload,
    sizeof(payload),
    "{\"node\":\"n16\",\"temperature\":%.1f,\"humidity\":%.1f,\"test\":true}",
    temperature,
    humidity
  );

  bool sent = mqtt.publish(
    DATA_TOPIC,
    payload
  );

  if (sent) {
    Serial.println("[MQTT] Test data published:");
    Serial.println(payload);
  } else {
    Serial.println("[MQTT] Publish failed.");
  }
}

// ========================================
// SETUP
// ========================================

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setBufferSize(256);
  mqtt.setKeepAlive(30);

  topicsConfigured =
    strcmp(DATA_TOPIC,
           "REPLACE_WITH_APPROVED_DATA_TOPIC") != 0 &&
    strcmp(STATUS_TOPIC,
           "REPLACE_WITH_APPROVED_STATUS_TOPIC") != 0;

  Serial.println();
  Serial.println("==============================");
  Serial.println(" SMART CCS - BLOCK 2 MQTT TEST");
  Serial.println("==============================");
  Serial.println("Node: n16");
  Serial.println("Mode: Dummy Sensor Data");

  if (!topicsConfigured) {
    Serial.println(
      "[CONFIG] Set approved MQTT topics first."
    );
  }

  connectWiFi();
}

// ========================================
// MAIN LOOP
// ========================================

void loop() {
  connectWiFi();

  if (WiFi.status() == WL_CONNECTED) {

    connectMQTT();

    if (mqtt.connected()) {
      mqtt.loop();

      unsigned long now = millis();

      if (now - lastPublish >=
          PUBLISH_INTERVAL_MS) {

        lastPublish = now;
        publishSensorData();
      }
    }
  }
}
