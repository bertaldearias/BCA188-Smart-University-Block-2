# SMART CCS — DATA REGISTRY
**Course:** BCA188  
**Project:** Smart University System — Smart CCS  
**Institution:** Mindanao State University – Iligan Institute of Technology  
**Block:** 2  
**Status:** Completed

---

## 1. Overview

This document contains the proposed data registry for the Smart CCS IoT Monitoring System.

The project consists of four subsystems with one ESP32 node each, for a total of 4 proposed ESP32 nodes.

Each registry entry identifies the node, sensor, parameter, monitoring location, purpose, MQTT topic, measurement unit, and publishing interval.

Data uniqueness is based on the combination of the parameter and the exact subject or monitoring location.

---

## 2. Proposed Data Registry

| Node | Sensor | Parameter | Subject / Location | Purpose | MQTT Topic | Unit | Interval |
|---|---|---|---|---|---|---|---|
| n01 | MQ-2 | Smoke and Combustible Gas Level | CCS Embedded Laboratory | Monitor smoke and combustible gas levels to detect potential fire-related hazards | `bca188/blockb/test/n01/gas` | ADC value | On change or 60 s |
| n01 | DHT22 | Temperature | CCS Embedded Laboratory | Monitor laboratory temperature | `bca188/blockb/test/n01/temperature` | °C | On change or 60 s |
| n01 | DHT22 | Relative Humidity | CCS Embedded Laboratory | Monitor laboratory humidity | `bca188/blockb/test/n01/humidity` | %RH | On change or 60 s |
| n02 | DHT11 | Temperature | CCS 3D Classroom | Monitor classroom temperature | `bca188/blockb/test/n02/temperature` | %RH | On change or 60 s |
| n02 | DHT11 | Relative Humidity | CCS 3D Classroom | Monitor classroom relative humidity | `bca188/blockb/test/n02/humidity` | %RH | On change or 60 s |
| n02 | SCD40 | CO2 Concentration | CCS 3D Classroom | Monitor CO2 concentration as an indicator of ventilation conditions | `bca188/blockb/test/n02/concentration` | ppm | On change or 60 s |
| n02 | MQ-2 | Gas Detection | CCS 3D Classroom | Monitor flammable gases and carbon monoxide | `bca188/blockb/test/n02/gas` | ppm | On change or 60 s |
| n03 | DHT22 | Air Temperature | CCS Men's Restroom | Monitor restroom temperature and detect unusually high temperatures | `bca188/blockb/test/n03/temperature` | °C | On change or 60 s |
| n03 | DHT22 | Relative Humidity | CCS Men's Restroom | Monitor restroom humidity and detect high humidity levels | `bca188/blockb/test/n03/humidity` | %RH | On change or 60 s |
| n03 | MQ-137 | Gas Sensor Readings | CCS Men's Restroom | Monitor gas sensor readings and output voltage | `bca188/blockb/test/n03/gas` | ADC / V | On change or 60 s |
| n04 | BH1750 | Outdoor Light Intensity | CCS Third Floor Hallway | Monitor changes in outdoor brightness | `bca188/blockb/test/n04/light` | lux | On change or 60 s |
| n04 | SHT31 | Outdoor Air Temperature | CCS Third Floor Hallway | Monitor outdoor air temperature | `bca188/blockb/test/n04/temperature` | °C | On change or 60 s |
| n04 | SHT31 | Outdoor Relative Humidity | CCS Third Floor Hallway | Monitor outdoor relative humidity | `bca188/blockb/test/n04/humidity` | %RH | On change or 60 s |

---

## 3. Subsystem Summary

| Group | Subsystem | Assigned Nodes | Monitoring Location |
|---|---|---|---|
| A | Smart Laboratory Monitoring System | n01 | CCS Embedded Laboratory |
| B | Smart Classroom | n02 | CCS 3D Classroom |
| C | Smart Restroom | n03 | CCS Men's Restroom |
| D | Smart Campus Weather Monitoring System | n04 | CCS Third Floor Hallway |

---

## 4. Data Uniqueness Policy

The project follows the BCA188 Unique Data Rule.

A data point is considered unique based on:

1. The quantity being measured.
2. The exact subject or location being monitored.

Different nodes may use the same sensor model when monitoring different locations or subjects.

For example:

- n01 measures humidity in the CCS Embedded Laboratory.
- n02 measures humidity in the CCS 3D Classroom.
- n04 measures outdoor humidity at the proposed weather monitoring location.

These represent different monitoring subjects or locations.

All measurements must be checked for duplication within Block 2 and against Block 1 before the registry freeze.

---

## 5. Important Clarifications

### Group A — Smart Laboratory Monitoring

- Environmental condition classification is derived from temperature and humidity measurements.
- Activity timestamps may be included as metadata.
- Noise classifications may be derived from relative sound readings.

### Group B — Smart Classroom

- The sound sensor model and measurement unit must be confirmed.
- Node n02 proposes both SCD40 and MQ-2 for CO2 concentration.
- Using both sensors for the same measurement and location may violate the Unique Data Rule. The final selection or a separately approved comparison must be confirmed.

### Group C — Smart Restroom

- Node owners, sensors, measurements, and exact locations are pending submission.
- Sensor selection and placement must respect restroom users' privacy.
- No images, voice recordings, or personally identifiable information should be collected.

### Group D — Smart Campus Weather Monitoring

- BH1750 measures light intensity, not exact weather conditions.
- SHT31 measures temperature and relative humidity at its installation location.
- Outdoor electronics must be protected from rain and environmental exposure.

---

## 6. MQTT Configuration

The project uses the instructor-managed MQTT broker.

**MQTT TCP Port:** 8443  
**Dashboard WebSocket Port:** 3001

The MQTT broker address, Block 2 username, password, and approved topic format are provided separately by the instructor.

Actual credentials must not be stored in this document or committed to GitHub.

MQTT topics in the registry are temporarily marked 3001 until the authorized topic structure is finalized.

---

## 8. Registry Status

**Current Status:** Completed and Finalized

The registry has been completed and finalized, covering the proposed sensors, locations, data measurements, and MQTT topics for the SMART CCS system.

It serves as the official reference for the data structure and MQTT communication of all ESP32 nodes and the centralized dashboard.
