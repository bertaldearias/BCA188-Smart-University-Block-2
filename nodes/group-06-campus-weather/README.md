# Group 6 — Smart Campus Weather Monitoring System

This folder contains the ESP32 Arduino firmware and documentation for the Smart Campus Weather Monitoring System.

## Subsystem Overview

The Smart Campus Weather Monitoring System is an IoT-based subsystem designed to monitor selected outdoor environmental conditions within the MSU-IIT College of Computer Studies campus area.

It uses three ESP32 nodes equipped with environmental sensors to collect real-time data and transmit readings through the instructor-managed MQTT broker to the centralized Smart CCS dashboard.

## Proposed Nodes

### Node 16 — Arias

**Node Name:** Outdoor Light Intensity Monitor

**Sensor:** BH1750 Light Intensity Sensor

**Data Collected:**
- Outdoor light intensity (lux)

**Purpose:**

To measure outdoor ambient light intensity and monitor changes in brightness throughout the day, providing information about sunlight and shaded conditions in the selected monitoring area.

### Node 17 — William

**Node Name:** Rain Detection Monitor

**Sensor:** YL-83 Rain Sensor

**Data Collected:**
- Rain sensor wet/dry status

**Purpose:**

To detect moisture on the rain sensor plate and identify possible rainfall conditions within the selected outdoor monitoring area.

### Node 18 — Nashema

**Node Name:** Outdoor Temperature and Humidity Monitor

**Sensor:** SHT31 Temperature and Humidity Sensor

**Data Collected:**
- Outdoor air temperature (°C)
- Outdoor relative humidity (%RH)

**Purpose:**

To monitor outdoor air temperature and relative humidity, providing real-time information about environmental conditions and their changes throughout the day.

## Overall Objective

To design and develop an IoT-based Smart Campus Weather Monitoring System that collects and displays real-time outdoor environmental data, including light intensity, rain detection status, air temperature, and relative humidity.

The subsystem aims to provide accessible environmental information that supports campus awareness, outdoor activity planning, and observation of local weather conditions.

## System Architecture

```text
Node 16 — ESP32 + BH1750
          |
Node 17 — ESP32 + YL-83
          |
Node 18 — ESP32 + SHT31
          |
          v
  Wi-Fi Connection
          |
          v
 Instructor MQTT Broker
          |
          v
Smart CCS Central Dashboard
          |
          v
 Real-Time Weather Readings
```

Each node will publish its readings to the authorized Block 2 MQTT topics.

## Responsibilities

- Develop and program three ESP32 nodes using Arduino IDE.
- Collect environmental measurements according to the approved data registry.
- Publish sensor readings using the required MQTT data format.
- Implement node connection status and reconnection handling.
- Coordinate with the Integration Team to ensure successful dashboard integration.
- Test sensor readings and document the results.

## Sensor Installation Considerations

- Install the BH1750 where it can measure outdoor ambient light without unnecessary obstruction.
- Position the YL-83 sensing plate where rainfall can reach it, while protecting its electronics.
- Place the SHT31 in a shaded, ventilated, weather-protected sensor enclosure to reduce direct sunlight and moisture exposure.
- Protect ESP32 boards, wiring, and power connections from rain and other outdoor hazards.
- Obtain permission before installing sensors in the selected campus area.

## Limitations

- The BH1750 measures light intensity and cannot independently determine exact weather conditions.
- The YL-83 detects moisture on its plate, which may indicate rain but does not measure rainfall amount.
- The SHT31 measures local temperature and humidity at its installation location.
- The subsystem is intended for educational monitoring and is not a substitute for an official meteorological weather station.

## Data Registry

Proposed measurements are recorded in the repository's [data_registry.csv](../../data_registry.csv).

Final sensor locations, MQTT topics, and measurement intervals will be confirmed before deployment.

## Development Status

**Status:** Proposed — Pending Implementation and Testing

The three nodes are currently proposed and will be implemented and validated according to the BCA188 project schedule.
