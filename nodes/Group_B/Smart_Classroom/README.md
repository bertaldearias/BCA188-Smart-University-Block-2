# Group 2 — Smart Classroom Environmental Monitoring System

This folder contains the Arduino ESP32 firmware and documentation for the Smart Classroom subsystem. It monitors classroom conditions and identifies patterns that may affect students' learning experience.

## Overall Objective

To collect, monitor, and analyze classroom environmental data, including noise levels, temperature, humidity, lighting intensity, and CO₂ concentration, using ESP32 sensor nodes and a centralized web dashboard.

## Nodes

### Node 02

**Node:** Classroom Temperature and Humidity Monitoring

**Sensor:** DHT11 Temperature and Humidity Sensor

**Data Collected:**

- Classroom temperature (°C)
- Relative humidity (%)

**Purpose:** To monitor classroom temperature and humidity changes and identify conditions that may affect students' thermal comfort.

### Node 02

**Node:** Classroom Gas and Smoke Monitoring

**Sensor:** MQ-2 Gas and Smoke Sensor

**Data Collected:**

- Gas and smoke concentration (ppm)

**Purpose:** To detect gas leaks or smoke in the classroom and alert users when readings exceed safe thresholds.

### Node 02

**Node:** Classroom Carbon Dioxide Monitoring

**Sensor:** SCD40 CO₂ Sensor

**Data Collected:**

- Carbon dioxide concentration (ppm)

**Purpose:** To monitor classroom air quality and identify poor ventilation that may affect students' concentration and learning experience.

## Additional Responsibility: System Integration

Group 2 will coordinate the integration of ESP32 nodes with the centralized Smart CCS dashboard.

Their responsibilities include:

* Coordinating with Group 1 on MQTT topics and data formats.
* Checking whether sensor readings are correctly received and displayed on the dashboard.
* Verifying the online and offline status of ESP32 nodes.
* Assisting other groups in troubleshooting integration problems.

## Notes

Each member remains responsible for developing and testing their assigned ESP32 node.

Firmware will be added once the group's proposal is finalized.
