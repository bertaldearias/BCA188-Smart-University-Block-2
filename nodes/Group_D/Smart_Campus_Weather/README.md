# Group D — Smart Campus Weather Monitoring System

This folder contains the ESP32 firmware and documentation for the Smart Campus Weather Monitoring System.

---

## 1. Subsystem Overview

The Smart Campus Weather Monitoring System is an IoT-based subsystem designed to monitor environmental conditions within the MSU-IIT College of Computer Studies (CCS), specifically at the CCS 3rd Floor Hallway.

The system uses one ESP32 node equipped with two environmental sensors: the SHT31 Temperature and Humidity Sensor and the BH1750 Light Intensity Sensor.

The collected readings are transmitted through the instructor-managed MQTT broker to the centralized Smart CCS dashboard, where real-time sensor measurements and corresponding environmental indications are displayed.

---

## 2. Implemented Node

### Node 04

**Node Name:** CCS 3rd Floor Hallway Environmental Monitor

**Microcontroller:** ESP32

**Installation Location:** CCS 3rd Floor Hallway, MSU-IIT

#### Sensors
- SHT31 Temperature and Humidity Sensor
- BH1750 Light Intensity Sensor

#### Data Collected

**SHT31:**
- Air temperature (°C)
- Relative humidity (%RH)

**BH1750:**
- Light intensity (lux)

---

## 3. Sensor Functions and Purpose

### SHT31 — Temperature and Humidity Monitoring

The SHT31 monitors the air temperature and relative humidity at the CCS 3rd Floor Hallway.

#### Temperature Purpose
- Determine how warm or hot the hallway environment is.
- Monitor temperature changes throughout the day.
- Help identify possible increases in hallway temperature associated with sunlight exposure.
- Provide temperature-based environmental indications on the dashboard.

#### Proposed Temperature Threshold
- Below 30°C — Normal Temperature
- 30°C and above — Igang / Hot Environment

#### Humidity Purpose
- Monitor changes in the hallway's relative humidity.
- Identify high-humidity conditions.
- Provide possible rain-related indications based on configured humidity thresholds.

#### Proposed Humidity Thresholds
- Below 80% RH — Normal Humidity
- 80–89% RH — High Humidity
- 90–99% RH — Possible Rain
- 100% RH — Very High Humidity / Rain Likely

Note: Humidity readings alone cannot confirm rainfall. These classifications are environmental indications and not actual rain detection.

---

### BH1750 — Light Intensity Monitoring

The BH1750 measures the amount of ambient light reaching the CCS 3rd Floor Hallway in lux.

#### Purpose
- Monitor changes in hallway brightness.
- Determine whether the hallway is receiving strong daylight.
- Provide an indication of possible direct sunlight exposure.
- Help interpret the relationship between light intensity and temperature.

#### Proposed Light Intensity Threshold
- Below 12,000 lux — Normal / Bright Surroundings
- 12,000 lux and above — Strong Daylight / Possible Sunlight Exposure

The initial threshold is based on actual observed readings:

- Around 9,000+ lux — Bright surroundings, but the hallway has not yet been directly exposed to sunlight.
- Around 15,000+ lux — Stronger light intensity when sunlight reaches the hallway.

The BH1750 measures brightness, not heat. Temperature changes are monitored separately by the SHT31.

---

## 4. Combined Environmental Indications

The system uses readings from both sensors to provide a better understanding of the environmental conditions at the CCS 3rd Floor Hallway.

Examples of dashboard indications:

- High light intensity with normal temperature — Bright surroundings.
- High light intensity with elevated temperature — Possible sunlight exposure with increased hallway temperature.
- Humidity between 80–89% RH — High humidity.
- Humidity between 90–99% RH — Possible rain-related condition.
- Humidity reaching 100% RH — Very high humidity / rain likely.

These indications are intended to help users understand environmental changes in the monitored hallway.

---

## 5. System Architecture

### Node 04 — Smart Campus Weather

```mermaid
flowchart TD
    NODE["Node 04 — ESP32"]

    NODE --> SHT["SHT31"]
    NODE --> BH["BH1750"]

    SHT --> TEMP["Temperature and Humidity"]
    BH --> LIGHT["Light Intensity (lux)"]

    TEMP --> WIFI["Wi-Fi Connection"]
    LIGHT --> WIFI

    WIFI --> MQTT["Instructor MQTT Broker"]
    MQTT --> DASH["Smart CCS Central Dashboard"]

    DASH --> READINGS["Real-Time Sensor Readings"]
    READINGS --> INDICATIONS["Environmental Indications<br/>Temperature, Humidity, and<br/>Possible Sunlight Exposure"]

    classDef node fill:#263f66,color:#ffffff,stroke:#1b2d49,stroke-width:2px;
    classDef sensor fill:#dce8f7,color:#263f66,stroke:#7898c5,stroke-width:1.5px;
    classDef data fill:#edf3fa,color:#263f66,stroke:#9bb5d6;
    classDef system fill:#d9e6d2,color:#263f66,stroke:#8ba77c;

    class NODE node;
    class SHT,BH sensor;
    class TEMP,LIGHT data;
    class WIFI,MQTT,DASH,READINGS,INDICATIONS system;
```

Node 04 publishes its sensor readings to the authorized Group D MQTT topics according to the approved project data registry.

---

## 6. Responsibilities

- Develop and program Node 04 using the ESP32 and Arduino IDE.
- Integrate the SHT31 and BH1750 sensors into one ESP32 node.
- Collect temperature, humidity, and light intensity measurements.
- Implement the agreed threshold-based environmental indications.
- Publish sensor readings using the required MQTT data format.
- Implement node connection status and reconnection handling.
- Coordinate with the Integration Team for successful dashboard integration.
- Test sensor readings and document the results.

---

## 7. Sensor Installation Considerations

The Node 04 monitoring system is intended to be installed at the CCS 3rd Floor Hallway, MSU-IIT.

- Position the BH1750 where it can measure ambient light and possible sunlight exposure in the hallway.
- Place the SHT31 in a shaded and ventilated position to measure surrounding air temperature and humidity.
- Ensure both sensors represent the environmental conditions of the selected hallway area.
- Protect the ESP32 board, sensors, and wiring from moisture and other environmental hazards.
- Avoid placing the sensors near artificial heat sources that may affect readings.
- Obtain permission before installing the node in the selected campus area.

---

## 8. Limitations

- The BH1750 measures light intensity and cannot independently confirm direct sunlight exposure or temperature.
- The SHT31 measures local air temperature and relative humidity at its installation location.
- High humidity may indicate moisture-rich air but does not automatically mean rainfall.
- The system uses threshold-based environmental indications and does not provide official weather forecasts.
- Sensor readings may vary depending on installation location, environmental conditions, and sensor calibration.
- A separate rain sensor is required to confirm actual rainfall.

---

## 9. Data Registry

Sensor measurements, MQTT topic assignments, and related configurations are documented in the repository's [DATA_REGISTRY.md](../../DATA_REGISTRY.md).

Node 04 follows the approved data registry and integration requirements.

Final MQTT topics, measurement intervals, and sensor configurations will follow the approved project specifications.

---

## 10. Development Status

**Status:** Implemented — Pending Final Testing and Validation

Node 04 integrates the SHT31 and BH1750 sensors into a single ESP32 node.

The system collects temperature, humidity, and light intensity readings and provides threshold-based environmental indications for display on the Smart CCS Central Dashboard.

The proposed thresholds will be validated through actual sensor testing and calibration before final deployment.
