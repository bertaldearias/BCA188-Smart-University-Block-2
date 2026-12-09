# Group B — Smart Classroom Environmental Monitoring System

This folder contains the ESP32 firmware and documentation for the Smart Classroom Environmental Monitoring System.

---

## 1. Subsystem Overview

The Smart Classroom Environmental Monitoring System is an IoT-based subsystem designed to monitor classroom environmental conditions that may affect students' comfort, health, and learning experience.

The system uses one ESP32 node equipped with three environmental monitoring sensors: the DHT11 Temperature and Humidity Sensor, the MQ-2 Gas and Smoke Sensor, and the SCD40 CO₂ Sensor.

The collected readings are transmitted through the instructor-managed MQTT broker to the centralized Smart CCS dashboard, where real-time sensor measurements and corresponding environmental indications are displayed.

The system aims to provide information about classroom conditions and help identify environmental factors that may affect the learning environment.

---

## 2. Implemented Node

### Node 02

**Node Name:** Smart Classroom Environmental Monitoring System

**Microcontroller:** ESP32

#### Sensors
- DHT11 Temperature and Humidity Sensor
- MQ-2 Gas and Smoke Sensor
- SCD40 CO₂ Sensor

#### Data Collected

**DHT11:**
- Classroom temperature (°C)
- Relative humidity (%RH)

**MQ-2:**
- Analog gas sensor readings
- Smoke-related sensor readings
- Combustible gas detection levels
- Changes in detected gas sensor readings

**SCD40:**
- Carbon dioxide concentration (ppm)

---

## 3. Sensor Functions and Purpose

### DHT11 — Temperature and Humidity Monitoring

The DHT11 monitors classroom temperature and relative humidity to identify environmental conditions that may affect students' thermal comfort.

#### Temperature Purpose
- Monitor classroom temperature.
- Identify elevated or low temperature conditions.
- Observe temperature changes throughout the day.
- Provide temperature-based environmental indications.

#### Humidity Purpose
- Monitor classroom relative humidity.
- Identify low or high humidity conditions.
- Observe changes in indoor humidity.
- Provide humidity-based environmental indications.

#### Threshold Configuration
Temperature and humidity thresholds will follow the agreed project specifications and will be validated through actual sensor testing.

---

### MQ-2 — Gas and Smoke Monitoring

The MQ-2 sensor monitors changes in smoke-related and combustible gas readings inside the classroom.

#### Purpose
- Detect changes in smoke-related sensor readings.
- Monitor combustible gas concentrations.
- Identify sudden increases in analog sensor values.
- Provide threshold-based hazard indications.
- Support warning notifications when configured thresholds are exceeded.

#### Monitoring Conditions
- Normal sensor readings
- Elevated smoke-related readings
- Increased combustible gas sensor readings
- Sudden changes in detected gas levels
- Readings exceeding predefined thresholds

#### Important Note
The MQ-2 can detect smoke and various combustible gases but cannot independently confirm an actual fire or identify the exact type and source of detected gas. Its readings require appropriate calibration.

---

### SCD40 — Carbon Dioxide Monitoring

The SCD40 measures carbon dioxide concentration inside the classroom to provide information about indoor air conditions and ventilation.

#### Purpose
- Monitor classroom CO₂ concentration.
- Identify elevated carbon dioxide levels.
- Observe changes in classroom air conditions.
- Provide ventilation-related environmental indications.
- Help identify conditions associated with insufficient ventilation.

#### Data Collected
- Carbon dioxide concentration (ppm)

#### Threshold Configuration
CO₂ classification thresholds will follow the agreed project specifications and will be validated through actual sensor testing.

The SCD40 measures carbon dioxide concentration and does not directly measure all indoor air pollutants.

---

## 4. Main Monitoring Parameters

| Parameter | Sensor | Main Function |
|---|---|---|
| Temperature | DHT11 | Monitors classroom temperature |
| Relative Humidity | DHT11 | Monitors classroom humidity |
| Smoke and Combustible Gases | MQ-2 | Monitors smoke-related and combustible gas readings |
| Carbon Dioxide | SCD40 | Measures classroom CO₂ concentration |

---

## 5. Combined Environmental Indications

Node 02 combines readings from the DHT11, MQ-2, and SCD40 sensors to provide a better understanding of classroom environmental conditions.

Examples of possible dashboard indications:

- Normal temperature — Classroom temperature is within the configured range.
- Elevated temperature — Classroom temperature exceeds the configured threshold.
- High humidity — Relative humidity exceeds the configured threshold.
- Elevated MQ-2 readings — Potential smoke or combustible gas indication.
- Increased CO₂ concentration — Possible ventilation-related concern.
- Normal sensor readings — No monitored parameter currently exceeds its configured threshold.

These indications are based on sensor readings and predefined thresholds. They are intended to help users understand classroom environmental conditions and do not independently confirm the presence of a hazardous condition.

---

## 6. System Architecture

### Node 02 — Smart Classroom

```mermaid
flowchart TD
    NODE["Node 02 — ESP32"]

    NODE --> DHT["DHT11"]
    NODE --> MQ2["MQ-2"]
    NODE --> SCD["SCD40"]

    DHT --> TEMP["Temperature and Humidity"]
    MQ2 --> GAS["Smoke and Gas Readings"]
    SCD --> CO2["CO₂ Concentration (ppm)"]

    TEMP --> PROCESS["Sensor Data Processing"]
    GAS --> PROCESS
    CO2 --> PROCESS

    PROCESS --> WIFI["Wi-Fi Connection"]
    WIFI --> MQTT["Instructor MQTT Broker"]
    MQTT --> DASH["Smart CCS Central Dashboard"]
    DASH --> READINGS["Real-Time Sensor Readings"]
    READINGS --> INDICATIONS["Classroom Environmental Indications"]

    classDef node fill:#263f66,color:#ffffff,stroke:#1b2d49,stroke-width:2px;
    classDef sensor fill:#dce8f7,color:#263f66,stroke:#7898c5,stroke-width:1.5px;
    classDef data fill:#edf3fa,color:#263f66,stroke:#9bb5d6;
    classDef system fill:#d9e6d2,color:#263f66,stroke:#8ba77c;
    class NODE node;
    class DHT,MQ2,SCD sensor;
    class TEMP,GAS,CO2 data;
    class PROCESS,WIFI,MQTT,DASH,READINGS,INDICATIONS system;
```

Node 02 collects readings from all three sensors using a single ESP32 microcontroller.

The ESP32 processes the sensor measurements and publishes the corresponding telemetry through MQTT.

The centralized Smart CCS dashboard receives the published data and displays the classroom environmental measurements and classifications.

---

## 7. Responsibilities

- Develop and program Node 02 using the ESP32.
- Integrate the DHT11 sensor for temperature and humidity monitoring.
- Integrate the MQ-2 sensor for gas and smoke monitoring.
- Integrate the SCD40 sensor for carbon dioxide monitoring.
- Collect and process classroom environmental measurements.
- Implement threshold-based environmental classifications.
- Publish sensor readings through MQTT.
- Implement Wi-Fi and MQTT connection handling.
- Coordinate with Group A regarding MQTT topics and data formats.
- Coordinate with the Integration Team for successful dashboard integration.
- Test sensor readings and communication reliability.
- Document implementation results and sensor limitations.

---

## 8. Sensor Installation Considerations

Node 02 is intended to be installed inside the selected classroom.

### DHT11
- Position the sensor in a ventilated area representative of classroom conditions.
- Avoid direct exposure to sunlight.
- Keep it away from artificial heat sources that could affect readings.

### MQ-2
- Position the sensor where it can monitor the surrounding classroom air.
- Ensure adequate ventilation around the sensor.
- Avoid locations that may produce misleading readings.
- Protect the ESP32 board and electrical connections.

### SCD40
- Position the sensor where it can measure representative classroom air.
- Avoid placing it directly near students' faces or other localized sources of exhaled air.
- Follow the manufacturer's recommended installation and operating conditions.
- Allow sufficient airflow around the sensor.

All sensors should be installed in appropriate locations where their readings can represent the environmental conditions of the monitored classroom.

Obtain permission before installing the monitoring device in the selected campus area.

---

## 9. Limitations

- **DHT11:** Measures ambient temperature and relative humidity but has limited accuracy compared with more advanced environmental sensors.
- **MQ-2:** Detects smoke and various combustible gases but cannot independently confirm an actual fire.
- **MQ-2:** Cannot identify the exact type or source of detected gas.
- **SCD40:** Measures carbon dioxide concentration but does not directly measure every indoor air pollutant.
- **System:** Uses threshold-based classifications that depend on sensor calibration and project specifications.
- **System:** Sensor readings may vary depending on installation location and environmental conditions.
- **System:** MQTT communication depends on network availability and broker connectivity.

---

## 10. Data Registry

Sensor measurements, MQTT topic assignments, and related configurations are documented in the repository's [DATA_REGISTRY.md](../../DATA_REGISTRY.md).

Node 02 follows the approved Group B data registry and integration requirements.

Final MQTT topics, measurement intervals, and sensor configurations will follow the approved project specifications.

---

## 11. Development Status

**Status:** Development and Integration — Pending Final Testing and Validation

Node 02 integrates the DHT11, MQ-2, and SCD40 sensors into a single ESP32 monitoring node.

The system collects classroom temperature, humidity, smoke-related gas readings, and carbon dioxide concentration measurements.

The collected data will be transmitted through the instructor-managed MQTT broker to the Smart CCS Central Dashboard.

Sensor thresholds, calibration, MQTT integration, and environmental classifications will be validated through actual hardware testing before final deployment.
