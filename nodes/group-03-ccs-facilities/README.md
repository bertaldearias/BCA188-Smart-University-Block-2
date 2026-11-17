# Group 3 - Smart CCS Facilities

This folder contains the Arduino ESP32 firmware and documentation for the Smart CCS Facilities subsystem.

## Subsystem Overview



## Proposed Nodes

### Node 7 — ESTORES

**Node Name:** CCS Elevator Ride Monitor

**Sensor:** MPU6050 accelerometer/gyroscope

**Data Collected:**
- Trip count (number of rides) and ride vibration level

**Purpose:**

Show how heavily the elevator is used and give early hints of wear, such as rough or shaky rides.

### Node 8 - ANTONIO

**Node Name:** CCS Elevator Door Monitor

**Sensor:** Magnetic reed switch with magnet

**Data Collected:**
- Door open/closed state and open duration

**Purpose:**

Detect a door that is stuck or held open too long, and count door cycles as a wear indicator.

### Node 9 - GUINOO

**Node Name:** CCS Elevator Cabin Climate Node

**Sensor:** DHT22 or SHT31

**Data Collected:**
- Cabin temperature and humidity

**Purpose:**

Check that the cabin stays comfortable and safe for riders, and spot heat or moisture problems. 

## Overall Objective


## Responsibilities

- Develop and program three assigned ESP32 nodes using Arduino IDE.
- Collect unique sensor measurements based on the approved data registry.
- Publish sensor readings to the authorized MQTT topics.
- Coordinate with the Integration Team to ensure successful data transmission.
- Test and document each node's functionality.

## Notes

Specific sensors, monitoring locations, and data measurements will be added once the group's proposal is finalized and approved.

Each member is responsible for developing and testing their assigned ESP32 node.
