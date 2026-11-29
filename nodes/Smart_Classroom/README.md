# Group 2 — Smart Classroom Environmental Monitoring System

This folder contains the Arduino ESP32 firmware and documentation for the Smart Classroom subsystem. It monitors classroom conditions and identifies patterns that may affect students' learning experience.

## Overall Objective

To collect, monitor, and analyze classroom environmental data, including noise levels, temperature, humidity, lighting intensity, and CO₂ concentration, using ESP32 sensor nodes and a centralized web dashboard.

## Nodes

### Node 04 — LOMO

**Node:** Classroom Temperature and Humidity Monitoring

**Sensor:** DHT22 Temperature and Humidity Sensor

**Data Collected:**

* Classroom temperature (°C)
* Relative humidity (%)

**Purpose:** To monitor classroom temperature and humidity changes and identify conditions that may affect students' thermal comfort.

### Node 05 — HAYAHAY

**Node:** Classroom Noise and Lighting Monitoring

**Sensors:**

* Sound Level Sensor
* BH1750 Light Intensity Sensor

**Data Collected:**

* Classroom noise level (dB)
* Lighting intensity (lux)

**Purpose:** To monitor classroom noise and lighting conditions to identify possible distractions and inadequate lighting that may affect the learning environment.

### Node 06 — PANSOY

**Node:** Classroom Air Quality Monitoring

**Sensor:** MH-Z19B CO₂ Sensor

**Data Collected:**

* CO₂ concentration (ppm)

**Purpose:** To monitor classroom CO₂ levels and identify possible ventilation concerns that may affect indoor air quality.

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
