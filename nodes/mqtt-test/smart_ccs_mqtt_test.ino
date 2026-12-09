
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include "secrets.h"

// =====================================================
// SMART CCS - ALL GROUPS MQTT TESTER
// Groups A, B, C, D
// One ESP32 publishing simulated sensor readings
// =====================================================

// -----------------------------------------------------
// MQTT CONNECTION
// -----------------------------------------------------

const char* MQTT_HOST = "parcival.tail9482ee.ts.net";
const int MQTT_PORT = 8443;

WiFiClientSecure secureClient;
PubSubClient mqttClient(secureClient);

// -----------------------------------------------------
// PUBLISH INTERVAL
// -----------------------------------------------------

unsigned long previousPublish = 0;
const unsigned long PUBLISH_INTERVAL = 5000;

// -----------------------------------------------------
// GROUP A - NODE 01
// MQ-2 + DHT22
// -----------------------------------------------------

const char* A_TEMP =
  "bca188/blockb/test/n01/temperature";

const char* A_HUM =
  "bca188/blockb/test/n01/humidity";

const char* A_SMOKE =
  "bca188/blockb/test/n01/smoke";

// -----------------------------------------------------
// GROUP B - NODE 02
// DHT11 + MQ-2 + SCD40
// -----------------------------------------------------

const char* B_TEMP =
  "bca188/blockb/test/n02/temperature";

const char* B_HUM =
  "bca188/blockb/test/n02/humidity";

const char* B_GAS =
  "bca188/blockb/test/n02/gas";

const char* B_CO2 =
  "bca188/blockb/test/n02/co2";

// -----------------------------------------------------
// GROUP C - NODE 03
// DHT11 + MQ-137
// Based on the uploaded Group C firmware
// -----------------------------------------------------

const char* C_TEMP =
  "bca188/blockb/test/n03/temperature";

const char* C_HUM =
  "bca188/blockb/test/n03/humidity";

const char* C_GAS_RAW =
  "bca188/blockb/test/n03/gas/raw";

const char* C_GAS_VOLTAGE =
  "bca188/blockb/test/n03/gas/voltage";

// -----------------------------------------------------
// GROUP D - NODE 04
// SHT31 + BH1750
// -----------------------------------------------------

const char* D_TEMP =
  "bca188/blockb/test/n04/temperature";

const char* D_HUM =
  "bca188/blockb/test/n04/humidity";

const char* D_LIGHT =
  "bca188/blockb/test/n04/light";

// =====================================================
// HELPER FUNCTIONS
// =====================================================

// Generate a random floating-point value
float randomFloat(float minimum, float maximum) {
  return minimum +
    ((float)random(0, 10000) / 10000.0) *
    (maximum - minimum);
}

// Publish a numerical value
void publishReading(const char* topic, float value) {

  if (!mqttClient.connected()) {
    Serial.println("MQTT disconnected. Skipping publish.");
    return;
  }

  char payload[24];
  dtostrf(value, 1, 2, payload);

  bool success = mqttClient.publish(topic, payload, false);

  Serial.print(success ? "[PUBLISHED] " : "[FAILED] ");
  Serial.print(topic);
  Serial.print(" = ");
  Serial.println(payload);
}

// =====================================================
// WIFI CONNECTION
// =====================================================

void connectWiFi() {

  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.println();
  Serial.print("Connecting to Wi-Fi: ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi connected!");

  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());
}

// =====================================================
// MQTT CONNECTION
// =====================================================

void connectMQTT() {

  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  while (!mqttClient.connected()) {

    Serial.println();
    Serial.println("Connecting to MQTT broker...");

    String clientId = "SmartCCS-AllGroups-";
    clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

    if (mqttClient.connect(
          clientId.c_str(),
          MQTT_USERNAME,
          MQTT_PASSWORD
        )) {

      Serial.println("MQTT connected!");

    } else {

      Serial.print("MQTT connection failed. State: ");
      Serial.println(mqttClient.state());

      Serial.println("Retrying in 3 seconds...");
      delay(3000);
    }
  }
}

// =====================================================
// GROUP A - NODE 01
// MQ-2 + DHT22
// =====================================================

void publishGroupA() {

  float temperature = randomFloat(26.0, 35.0);
  float humidity = randomFloat(55.0, 90.0);

  // Simulated smoke indicator only.
  // Not actual MQ-2 ppm.
  float smoke = randomFloat(100.0, 700.0);

  Serial.println();
  Serial.println("========== GROUP A | NODE 01 ==========");

  publishReading(A_TEMP, temperature);
  publishReading(A_HUM, humidity);
  publishReading(A_SMOKE, smoke);
}

// =====================================================
// GROUP B - NODE 02
// DHT11 + MQ-2 + SCD40
// =====================================================

void publishGroupB() {

  float temperature = randomFloat(25.0, 36.0);
  float humidity = randomFloat(50.0, 90.0);

  // Simulated gas indicator only.
  // Not actual MQ-2 ppm.
  float gas = randomFloat(100.0, 800.0);

  // Simulated CO2 concentration.
  // Not an actual SCD40 reading.
  float co2 = randomFloat(450.0, 1500.0);

  Serial.println();
  Serial.println("========== GROUP B | NODE 02 ==========");

  publishReading(B_TEMP, temperature);
  publishReading(B_HUM, humidity);
  publishReading(B_GAS, gas);
  publishReading(B_CO2, co2);
}

// =====================================================
// GROUP C - NODE 03
// DHT11 + MQ-137
// =====================================================

void publishGroupC() {

  float temperature = randomFloat(25.0, 35.0);
  float humidity = randomFloat(55.0, 90.0);

  // Simulate a raw 12-bit ADC reading.
  int gasRaw = random(500, 3000);

  // Same voltage calculation used in Group C firmware:
  // ADC voltage = (raw / 4095) * 3.3
  // Sensor voltage = ADC voltage * 2.0
  float adcVoltage =
    (gasRaw / 4095.0) * 3.3;

  float gasVoltage = adcVoltage * 2.0;

  Serial.println();
  Serial.println("========== GROUP C | NODE 03 ==========");

  publishReading(C_TEMP, temperature);
  publishReading(C_HUM, humidity);
  publishReading(C_GAS_RAW, gasRaw);
  publishReading(C_GAS_VOLTAGE, gasVoltage);

  Serial.println("Note: MQ-137 values are simulated.");
  Serial.println("Raw ADC is not calibrated ammonia ppm.");
}

// =====================================================
// GROUP D - NODE 04
// SHT31 + BH1750
// =====================================================

void publishGroupD() {

  float temperature = randomFloat(26.0, 35.0);
  float humidity = randomFloat(60.0, 100.0);

  // Simulated BH1750 light intensity in lux.
  float light = randomFloat(5000.0, 18000.0);

  Serial.println();
  Serial.println("========== GROUP D | NODE 04 ==========");

  publishReading(D_TEMP, temperature);
  publishReading(D_HUM, humidity);
  publishReading(D_LIGHT, light);
}

// =====================================================
// PUBLISH ALL GROUPS
// =====================================================

void publishAllGroups() {

  Serial.println();
  Serial.println("========================================");
  Serial.println("       PUBLISHING ALL GROUPS");
  Serial.println("========================================");

  publishGroupA();
  publishGroupB();
  publishGroupC();
  publishGroupD();

  Serial.println();
  Serial.println("========================================");
  Serial.println("       ALL GROUPS PUBLISHED");
  Serial.println("========================================");
}

// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("========================================");
  Serial.println("     SMART CCS MQTT TEST SYSTEM");
  Serial.println("========================================");
  Serial.println("Group A - Node 01");
  Serial.println("Group B - Node 02");
  Serial.println("Group C - Node 03");
  Serial.println("Group D - Node 04");
  Serial.println("========================================");

  randomSeed(esp_random());

  connectWiFi();

  // Temporary TLS configuration used in the
  // existing school prototype.
  // Certificate verification is disabled.
  secureClient.setInsecure();

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setBufferSize(512);
  mqttClient.setKeepAlive(30);
  mqttClient.setSocketTimeout(5);

  connectMQTT();

  Serial.println();
  Serial.println("Setup complete!");
  Serial.println("Publishing interval: 5 seconds");
}

// =====================================================
// MAIN LOOP
// =====================================================

void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  if (!mqttClient.connected()) {
    connectMQTT();
  }

  mqttClient.loop();

  unsigned long currentMillis = millis();

  if (currentMillis - previousPublish >= PUBLISH_INTERVAL) {

    previousPublish = currentMillis;

    if (mqttClient.connected()) {
      publishAllGroups();
    }
  }
}
