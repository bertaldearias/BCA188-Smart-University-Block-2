# Group 4 — Smart Student Study Area

This folder contains the Arduino ESP32 firmware and documentation for the Smart Student Study Area subsystem.

## Subsystem Location

**CCS Building — 4th Floor, Left Wing (Open Study Area)**

The monitoring area is an open, non-enclosed study space without a dedicated ventilation system.

## Proposed Nodes

### Node 10 — Gallarde
**Node Name:** Noise Level Monitor  
**Sensor:** MAX4466 Sound Sensor

**Data Collected:**
- Relative sound level
- Noise classification (Quiet, Moderate, or Noisy)

**Purpose:** To monitor ambient noise conditions and identify periods when the study area is quiet, moderately noisy, or excessively noisy.

### Node 11 — Martin
**Node Name:** Seat Availability Monitor  
**Sensors:** HC-SR04 Ultrasonic Sensor and HC-SR501 PIR Motion Sensor

**Data Collected:**
- Seat occupancy status (Available or Occupied)
- Motion detection status
- Estimated unattended-seat status

**Purpose:** To monitor seat availability and help students identify available seats. The system may also estimate whether a seat appears unattended for a certain period.

### Node 12 — Cobrado
**Node Name:** Temperature and Humidity Monitor  
**Sensor:** DHT22 Temperature and Humidity Sensor

**Data Collected:**
- Air temperature (°C)
- Relative humidity (%RH)

**Purpose:** To monitor environmental conditions in the open study area and provide real-time temperature and humidity information.

## Overall Objective

To design and develop an IoT-based Smart Student Study Area Monitoring System capable of collecting and displaying real-time information about ambient noise levels, seat availability, and environmental conditions within the CCS 4th Floor Left Wing Open Study Area.

The subsystem aims to support student comfort, improve space utilization, and promote a conducive learning environment.

## Responsibilities

- Develop and program three ESP32 nodes using Arduino IDE.
- Collect unique sensor measurements according to the approved data registry.
- Publish sensor readings to the authorized MQTT topics.
- Coordinate with the Integration Team.
- Test and document each node's functionality.

## Privacy and Limitations

- The noise sensor will be used for relative sound measurements only, not voice recording.
- The seat monitoring node will detect occupancy and movement without identifying individuals.
- Unattended-seat status is only an estimate and should not be treated as proof that a student has abandoned a seat.
- The DHT22 measures conditions in the open study area and does not represent the temperature and humidity of the entire CCS building.

## Development Status

**Status:** Proposed — Pending Implementation and Testing
