# Group 3 - Smart CCS Facilities

This folder contains the Arduino ESP32 firmware and documentation for the Smart CCS Facilities subsystem.

## Subsystem Overview

Smart CCS Facilities covers shared college facilities. Our group focuses on the **CCS elevator**, which is small and basic and has none of the built-in monitoring that modern elevators have. As a result, nobody can tell how the elevator is being used or whether it is starting to wear out, and problems like a stuck door or a hot, stuffy cabin are only noticed after they happen.

Our subsystem is a **Smart Elevator Retrofit Monitor**: three low-cost ESP32 nodes added from the outside, with no connection to the elevator's controls, wiring, or power panel. Each node measures a different quantity, and together they show how the elevator is used, how its door behaves, and what conditions riders experience.

| Node | Member | Subject | Measures |
|---|---|---|---|
| 7 | Estores | Elevator cabin movement | Trip count and ride vibration |
| 8 | Antonio | Elevator door | Door open/closed state and open duration |
| 9 | Guinoo | Elevator cabin interior | Cabin temperature and humidity |

All three nodes publish to the shared MQTT broker managed by the instructor, so their readings and online/offline status appear on the Smart CCS Dashboard.

Privacy and safety: the subsystem records only counts, door states, and environmental values. It uses no cameras or microphones and collects no personal or identifying information. All sensors are mounted externally and securely, with approval from the instructor and the elevator's maintenance personnel.

## Proposed Nodes

### Node 7 — ESTORES
**Node Name:** CCS Elevator Ride Monitor
**Sensor:** MPU6050 accelerometer/gyroscope
**Data Collected:**
- Trip count (number of rides) and ride vibration level

**Purpose:**
Show how heavily the elevator is used and give early hints of wear, such as rough or shaky rides.

### Node 8 — ANTONIO
**Node Name:** CCS Elevator Door Monitor
**Sensor:** Magnetic reed switch with magnet
**Data Collected:**
- Door open/closed state and open duration

**Purpose:**
Detect a door that is stuck or held open too long, and count door cycles as a wear indicator.

### Node 9 — GUINOO
**Node Name:** CCS Elevator Cabin Climate Node
**Sensor:** DHT11
**Data Collected:**
- Cabin temperature and humidity

**Purpose:**
Check that the cabin stays comfortable and safe for riders, and spot heat or moisture problems.

## Overall Objective

Our objective is to give the CCS elevator basic smart monitoring at a low cost, using non-invasive ESP32 sensor nodes. Specifically, we aim to:

- Record how often and when the elevator is used, to find peak hours.
- Track ride vibration over time, to give early hints of wear before a breakdown.
- Detect doors that are stuck or held open too long, and count door cycles.
- Monitor cabin temperature and humidity, to spot heat or moisture problems.
- Show live readings, online/offline status, trends, and a simple "Normal / Watch / Needs inspection" summary on the Smart CCS Dashboard.
- Provide data that helps maintenance staff plan service before problems occur.

The system provides usage insights and early maintenance hints only. It does not control the elevator or certify that it is safe.

## Responsibilities

- Develop and program three assigned ESP32 nodes using Arduino IDE.
- Collect unique sensor measurements based on the approved data registry.
- Publish sensor readings to the authorized MQTT topics.
- Coordinate with the Integration Team to ensure successful data transmission.
- Test and document each node's functionality.

## Notes

- Specific sensors, monitoring locations, and data measurements will be updated once the group's proposal is finalized and approved.
- Each member is responsible for developing and testing their assigned ESP32 node.
- Do not commit Wi-Fi or MQTT credentials. Keep them in a separate file listed in `.gitignore`.
