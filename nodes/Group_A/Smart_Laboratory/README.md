# Group A — Smart Laboratory Monitoring System

This folder contains the ESP32 firmware and documentation for the Smart Laboratory Monitoring System.

---

## 1. Subsystem Overview

The Smart Laboratory Monitoring System is an IoT-based subsystem designed to monitor fire-related hazards and environmental conditions inside a computer laboratory.

The system uses one ESP32 node equipped with two sensors: the MQ-2 Smoke and Combustible Gas Sensor and the DHT22 Temperature and Humidity Sensor.

The collected readings are transmitted through the MQTT broker to the centralized Smart CCS dashboard, where real-time sensor measurements, environmental conditions, and potential hazard indications are displayed.

The system aims to improve laboratory safety by helping administrators identify potentially hazardous conditions and monitor the laboratory environment.

---

## 2. Implemented Node

### Node 01

**Node Name:** Smart Laboratory Environmental and Fire Hazard Monitor

**Microcontroller:** ESP32

#### Sensors
- MQ-2 Smoke and Combustible Gas Sensor
- DHT22 Temperature and Humidity Sensor

#### Data Collected

**MQ-2:**
- Analog gas sensor readings
- Smoke and combustible gas detection levels
- Fire-related hazard classification
- Changes in detected gas sensor readings

**DHT22:**
- Air temperature (°C)
- Relative humidity (%RH)
- Environmental condition classification
- Temperature and humidity fluctuations

---

## 3. Sensor Functions and Purpose

### MQ-2 — Smoke and Combustible Gas Monitoring

The MQ-2 sensor monitors changes in gas concentration and smoke-related readings inside the computer laboratory.

#### Purpose
- Detect changes in smoke-related sensor readings.
- Monitor combustible gas concentrations.
- Identify sudden increases in analog sensor values.
- Provide threshold-based hazard indications.
- Trigger audible and visual warnings when configured thresholds are exceeded.

#### Monitoring Conditions
- Normal sensor readings
- Elevated smoke-related readings
- Increased combustible gas sensor readings
- Sudden changes in detected gas levels
- Readings exceeding predefined safety thresholds

#### Expected Outputs
- Real-time MQ-2 analog readings
- Normal or elevated hazard classification
- Audible warning through a buzzer
- Visual warning through LEDs
- MQTT transmission of sensor readings

#### Important Note
The MQ-2 can detect smoke and various combustible gases but cannot independently confirm the presence of an actual fire. Its readings may vary depending on gas type, sensor calibration, temperature, and humidity.

---

### DHT22 — Temperature and Humidity Monitoring

The DHT22 monitors the ambient temperature and relative humidity inside the computer laboratory.

#### Temperature Purpose
- Monitor the laboratory's surrounding air temperature.
- Identify elevated temperature conditions.
- Observe temperature fluctuations throughout the day.
- Provide temperature-based environmental classifications.

#### Humidity Purpose
- Monitor indoor relative humidity.
- Identify low or high humidity conditions.
- Observe changes in the laboratory's humidity levels.
- Provide humidity-based environmental classifications.

#### Expected Outputs
- Real-time temperature readings (°C)
- Real-time relative humidity readings (%RH)
- Environmental condition classifications
- MQTT transmission of sensor measurements

#### Threshold Configuration
Temperature and humidity thresholds will be configured based on the agreed project specifications and validated through actual sensor testing.

The DHT22 measures surrounding air conditions and does not directly measure the temperature of individual computers or electronic components.

---

## 4. Main Monitoring Parameters

| Parameter | Sensor | Main Function |
|---|---|---|
| Smoke and Combustible Gases | MQ-2 | Detects changes in smoke-related and combustible gas sensor readings |
| Temperature | DHT22 | Monitors ambient laboratory temperature |
| Relative Humidity | DHT22 | Monitors indoor humidity conditions |

---

## 5. Combined Monitoring and Hazard Indications

Node 01 combines readings from the MQ-2 and DHT22 sensors to provide a better understanding of the laboratory's environmental and safety conditions.

Examples of possible system indications:

- Normal MQ-2 readings — No elevated gas sensor readings detected.
- Elevated MQ-2 readings — Potential smoke or combustible gas indication.
- Sudden increase in MQ-2 readings — Possible abnormal gas sensor activity.
- Normal temperature — Laboratory temperature is within the configured range.
- Elevated temperature — Laboratory temperature exceeds the configured threshold.
- High humidity — Laboratory humidity exceeds the configured threshold.

When potentially hazardous MQ-2 readings are detected, the system can activate the buzzer and LED warning indicators.

These classifications are based on sensor readings and configured thresholds. They are intended as supplementary monitoring indications and should not be treated as definitive confirmation of a fire or other emergency.

---

## 6. System Architecture

### Node 01 — Smart Laboratory

```mermaid
flowchart TD
    NODE["Node 01 — ESP32"]

    NODE --> MQ2["MQ-2"]
    NODE --> DHT["DHT22"]

    MQ2 --> GAS["Smoke and Gas Readings"]
    DHT --> TEMP["Temperature and Humidity"]

    GAS --> PROCESS["Sensor Processing"]
    TEMP --> PROCESS

    PROCESS --> BUZZER["Buzzer (Audible Alert)"]
    PROCESS --> LED["LEDs (Visual Alert)"]

    PROCESS --> WIFI["Wi-Fi Connection"]
    WIFI --> MQTT["Instructor MQTT Broker"]
    MQTT --> DASH["Smart CCS Central Dashboard"]

    DASH --> READINGS["Real-Time Sensor Readings"]
    READINGS --> INDICATIONS["Environmental and Hazard Indications"]

    classDef node fill:#263f66,color:#ffffff,stroke:#1b2d49,stroke-width:2px;
    classDef sensor fill:#dce8f7,color:#263f66,stroke:#7898c5,stroke-width:1.5px;
    classDef data fill:#edf3fa,color:#263f66,stroke:#9bb5d6;
    classDef alert fill:#fce8d5,color:#7a3e12,stroke:#d99a55;
    classDef system fill:#d9e6d2,color:#263f66,stroke:#8ba77c;

    class NODE node;
    class MQ2,DHT sensor;
    class GAS,TEMP data;
    class BUZZER,LED alert;
    class PROCESS,WIFI,MQTT,DASH,READINGS,INDICATIONS system;
```

Node 01 collects readings from both sensors using a single ESP32 microcontroller.

The ESP32 processes the sensor measurements, evaluates the configured thresholds, and publishes sensor readings as scalar MQTT payloads.

The centralized Smart CCS dashboard receives the published data and displays the sensor measurements and monitoring classifications.

---

## 7. Responsibilities

- Develop and program Node 01 using the ESP32.
- Integrate the MQ-2 sensor for smoke and combustible gas monitoring.
- Integrate the DHT22 sensor for temperature and humidity monitoring.
- Collect and process sensor measurements.
- Implement threshold-based hazard and environmental classifications.
- Configure buzzer and LED warning indicators.
- Publish sensor readings through the registered MQTT topics.
- Implement Wi-Fi and MQTT connection handling.
- Coordinate with the Integration Team for dashboard integration.
- Perform sensor testing and threshold validation.
- Document implementation results and system limitations.

---

## 8. Sensor Installation Considerations

Node 01 is intended to be installed inside the selected computer laboratory.

### MQ-2
- Position the sensor where it can monitor the surrounding laboratory air.
- Avoid placing it near direct sources of contamination that could cause misleading readings.
- Ensure adequate ventilation around the sensor.
- Protect the ESP32 board and electrical connections.

### DHT22
- Position the sensor in a ventilated area representative of the laboratory's ambient conditions.
- Avoid direct exposure to sunlight.
- Keep it away from artificial heat sources that could affect temperature measurements.
- Avoid placing it directly against computers or other heat-generating equipment.

Both sensors should be installed in appropriate locations where their readings can represent the environmental conditions of the monitored laboratory.

Obtain permission before installing the monitoring device in the selected campus area.

---

## 9. Limitations

- **MQ-2:** Detects smoke and various combustible gases but cannot independently confirm an actual fire.
- **MQ-2:** Sensor readings are affected by gas type, calibration, temperature, and humidity.
- **MQ-2:** Cannot identify the exact type or source of detected gas.
- **DHT22:** Measures ambient air temperature and relative humidity but cannot directly measure individual computer or component temperatures.
- **DHT22:** Does not directly determine whether laboratory equipment is overheating.
- **System:** Uses configured thresholds to classify sensor readings. These classifications do not guarantee that a hazardous condition is present or absent.
- **System:** Sensor accuracy and response may vary depending on installation conditions and calibration.
- **System:** MQTT communication depends on network availability and broker connectivity.
- **System:** Serves as a supplementary laboratory monitoring and warning system, not a replacement for certified fire detection and protection equipment.

---

## 10. Data Registry

Sensor measurements, MQTT topic assignments, and related configurations are documented in the repository's [DATA_REGISTRY.md](../../DATA_REGISTRY.md).

Node 01 follows the approved Group A data registry and integration requirements.

Firmware publishes MQ-2 readings to `bca188/blockb/test/n01/gas` and valid DHT readings to `bca188/blockb/test/n01/temperature` and `bca188/blockb/test/n01/humidity`. Each MQTT payload is a plain scalar value, not JSON. Temperature and humidity are not published when the DHT reading is invalid.

---

## 11. Development Status

**Status:** Implemented — Pending Final Testing and Validation

Node 01 integrates the MQ-2 and DHT22 sensors into a single ESP32 monitoring node.

The system collects smoke-related gas readings, temperature, and humidity measurements and provides threshold-based environmental and hazard indications for display on the Smart CCS Central Dashboard.

Sensor thresholds, calibration, alert behavior, and MQTT integration will be validated through actual hardware testing before final deployment.
