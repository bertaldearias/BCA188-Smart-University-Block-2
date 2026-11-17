# SMART CCS — DATA REGISTRY
**Course:** BCA188  
**Project:** Smart University System — Smart CCS  
**Institution:** Mindanao State University – Iligan Institute of Technology  
**Block:** 2  
**Status:** Draft — Pending Final Verification and Approval

---

## 1. Overview

This document contains the proposed data registry for the Smart CCS IoT Monitoring System.

The project consists of six subsystems with three ESP32 nodes each, for a total of 18 proposed ESP32 nodes.

Each registry entry identifies the node owner, sensor, measured quantity, monitoring location, purpose, MQTT topic, measurement unit, and publishing interval.

Data uniqueness is based on the combination of the measured quantity and the exact subject or monitoring location.

---

## 2. Proposed Data Registry

| Node | Owner | Sensor | Quantity | Subject / Location | Purpose | MQTT Topic | Unit | Interval |
|---|---|---|---|---|---|---|---|---|
| n01 | Reuyan | DHT22 | Air Temperature | CCS Embedded Laboratory | Monitor laboratory temperature | TBD | °C | On change or 60 s |
| n01 | Reuyan | DHT22 | Relative Humidity | CCS Embedded Laboratory | Monitor laboratory humidity | TBD | %RH | On change or 60 s |
| n02 | Enad | HC-SR501 PIR | Motion Detection Status | CCS Embedded Laboratory | Detect movement and possible inactivity | TBD | Binary | On change or 60 s |
| n03 | Redelosa | MAX4466 | Relative Sound Level | CCS Embedded Laboratory | Monitor ambient noise conditions | TBD | Relative level | On change or 60 s |
| n04 | Lomo | DHT22 | Relative Humidity | Classroom (Exact Room TBD) | Monitor classroom humidity and thermal comfort | TBD | %RH | On change or 60 s |
| n05 | Hayahay | Sound Level Sensor (Model TBD) | Sound Level | Classroom (Exact Room TBD) | Monitor noise and possible distractions | TBD | TBD | On change or 60 s |
| n05 | Hayahay | BH1750 | Light Intensity | Classroom (Exact Room TBD) | Monitor classroom lighting conditions | TBD | lux | On change or 60 s |
| n06 | Pansoy | SCD40 | CO2 Concentration | Classroom (Exact Room TBD) | Monitor CO2 concentration as an indicator of ventilation conditions | TBD | ppm | On change or 60 s |
| n06 | Pansoy | MH-Z19B | CO2 Concentration | Classroom (Exact Room TBD) | Monitor CO2 concentration as an indicator of ventilation conditions | TBD | ppm | On change or 60 s |
| n07 | Estores | MPU6050 | Elevator Trip Count | CCS Elevator (Exact Elevator TBD) | Estimate the number of elevator trips | TBD | trips | On trip completion |
| n07 | Estores | MPU6050 | Elevator Vibration Level | CCS Elevator (Exact Elevator TBD) | Monitor ride vibration patterns | TBD | TBD | On change or 60 s |
| n08 | Antonio | Magnetic Reed Switch | Elevator Door State | CCS Elevator Door (Exact Elevator TBD) | Monitor door open and closed status | TBD | Binary | On change or 60 s |
| n08 | Antonio | Magnetic Reed Switch | Elevator Door Open Duration | CCS Elevator Door (Exact Elevator TBD) | Measure how long the door remains open | TBD | seconds | On door closing |
| n08 | Antonio | Magnetic Reed Switch | Elevator Door Cycle Count | CCS Elevator Door (Exact Elevator TBD) | Estimate the number of door opening and closing cycles | TBD | cycles | On cycle completion |
| n09 | Guinoo | DHT22 or SHT31 (TBD) | Cabin Temperature | CCS Elevator Cabin (Exact Elevator TBD) | Monitor elevator cabin temperature | TBD | °C | On change or 60 s |
| n09 | Guinoo | DHT22 or SHT31 (TBD) | Cabin Relative Humidity | CCS Elevator Cabin (Exact Elevator TBD) | Monitor elevator cabin humidity | TBD | %RH | On change or 60 s |
| n10 | Gallarde | MAX4466 | Relative Sound Level | CCS 4th Floor Left Wing Open Study Area | Monitor ambient noise conditions | TBD | Relative level | On change or 60 s |
| n11 | Martin | HC-SR04 and HC-SR501 PIR | Seat Occupancy Status | CCS 4th Floor Left Wing Open Study Area - Seat A (Proposed) | Estimate whether a monitored seat is available or occupied | TBD | Binary | On change or 60 s |
| n11 | Martin | HC-SR501 PIR | Motion Detection Status | CCS 4th Floor Left Wing Open Study Area - Seat A (Proposed) | Detect nearby movement to support occupancy monitoring | TBD | Binary | On change or 60 s |
| n12 | Cobrado | DHT22 | Air Temperature | CCS 4th Floor Left Wing Open Study Area | Monitor study area temperature | TBD | °C | On change or 60 s |
| n12 | Cobrado | DHT22 | Relative Humidity | CCS 4th Floor Left Wing Open Study Area | Monitor study area humidity | TBD | %RH | On change or 60 s |
| n13 | Labor | DHT22 | Air Temperature | Smart Restroom (Exact Location TBD) | Monitor restroom temperature and identify periods of unusually high temperature | TBD | °C | On change or 60 s |
| n14 | Taer | DHT22 | Relative Humidity | Smart Restroom (Exact Location TBD) | Monitor restroom humidity and identify periods of unusually high humidity | TBD | %RH | On change or 60 s |
| n15 | Quitoriano | MQ-135 | Raw Analog Gas Sensor Reading | Smart Restroom (Exact Location TBD) | Monitor gas-sensing readings and identify unusual values that may need better ventilation or inspection | TBD | Raw analog value | On change or 60 s |
| n16 | Arias | BH1750 | Outdoor Light Intensity | CCS Outdoor Area A (Proposed) | Monitor changes in outdoor brightness | TBD | lux | On change or 60 s |
| n17 | William | YL-83 | Rain Sensor Wet/Dry Status | CCS Outdoor Rain Station A (Proposed) | Detect moisture that may indicate rainfall | TBD | Binary | On change or 60 s |
| n18 | Nashema | SHT31 | Outdoor Air Temperature | CCS Outdoor Area A (Proposed) | Monitor outdoor air temperature | TBD | °C | On change or 60 s |
| n18 | Nashema | SHT31 | Outdoor Relative Humidity | CCS Outdoor Area A (Proposed) | Monitor outdoor relative humidity | TBD | %RH | On change or 60 s |

---

## 3. Subsystem Summary

| Group | Subsystem | Assigned Nodes | Monitoring Location |
|---|---|---|---|
| 1 | Smart Laboratory Monitoring System | n01–n03 | CCS Embedded Laboratory |
| 2 | Smart Classroom | n04–n06 | Classroom — Exact Room TBD |
| 3 | Smart CCS Facilities (Elevator Monitoring) | n07–n09 | CCS Elevator — Exact Elevator TBD |
| 4 | Smart Student Study Area | n10–n12 | CCS 4th Floor, Left Wing Open Study Area |
| 5 | Smart Restroom | n13–n15 | Exact Restroom TBD |
| 6 | Smart Campus Weather Monitoring System | n16–n18 | Selected CCS Outdoor Area — Exact Location TBD |

---

## 4. Data Uniqueness Policy

The project follows the BCA188 Unique Data Rule.

A data point is considered unique based on:

1. The quantity being measured.
2. The exact subject or location being monitored.

Different nodes may use the same sensor model when monitoring different locations or subjects.

For example:

- n01 measures humidity in the CCS Embedded Laboratory.
- n12 measures humidity in the CCS 4th Floor Left Wing Open Study Area.
- n18 measures outdoor humidity at the proposed weather monitoring location.

These represent different monitoring subjects or locations.

All measurements must be checked for duplication within Block 2 and against Block 1 before the registry freeze.

---

## 5. Important Clarifications

### Group 1 — Smart Laboratory Monitoring

- The confirmed monitoring location is the CCS Embedded Laboratory.
- Environmental condition classification is derived from temperature and humidity measurements.
- Activity timestamps may be included as metadata.
- Noise classifications may be derived from relative sound readings.

### Group 2 — Smart Classroom

- The exact classroom location must be confirmed.
- The sound sensor model and measurement unit must be confirmed.
- Node n06 proposes both SCD40 and MH-Z19B for CO2 concentration.
- Using both sensors for the same measurement and location may violate the Unique Data Rule. The final selection or a separately approved comparison must be confirmed.

### Group 3 — Smart CCS Facilities

- The exact elevator must be identified.
- Elevator trip count and vibration measurements require testing and validation.
- Door duration and cycle count are derived from door state changes.
- The vibration measurement unit must be specified.
- Node n09 must select either DHT22 or SHT31.
- Sensor installation requires authorization from campus facilities management.
- Monitoring must not interfere with elevator safety or operation.

### Group 4 — Smart Student Study Area

- The confirmed general location is the CCS 4th Floor Left Wing Open Study Area.
- The exact monitored seat must be identified.
- Noise classifications must be based on defined thresholds.
- Unattended-seat status is an estimate, not proof that a student has abandoned a seat.

### Group 5 — Smart Restroom

- Node owners, sensors, measurements, and exact locations are pending submission.
- Sensor selection and placement must respect restroom users' privacy.
- No images, voice recordings, or personally identifiable information should be collected.

### Group 6 — Smart Campus Weather Monitoring

- The exact outdoor monitoring location must be confirmed.
- BH1750 measures light intensity, not exact weather conditions.
- YL-83 detects moisture but does not measure rainfall amount.
- SHT31 measures temperature and relative humidity at its installation location.
- Outdoor electronics must be protected from rain and environmental exposure.

---

## 6. MQTT Configuration

The project uses the instructor-managed MQTT broker.

**MQTT TCP Port:** 1883  
**Dashboard WebSocket Port:** 9001

The MQTT broker address, Block 2 username, password, and approved topic format are provided separately by the instructor.

Actual credentials must not be stored in this document or committed to GitHub.

MQTT topics in the registry are temporarily marked `TBD` until the authorized topic structure is finalized.

---

## 7. Publishing Intervals

The proposed publishing intervals are shown in the registry.

Nodes are expected to publish meaningful changes and provide an update or heartbeat at least once every 60 seconds, following the instructor's requirements.

Event-based quantities, such as trip counts and door cycles, may publish when their values change, while still following the required heartbeat behavior.

Final publishing intervals will be confirmed during implementation and testing.

---

## 8. Pending Items Before Registry Freeze

- [ ] Confirm the exact monitoring classroom for Group 2.
- [ ] Confirm Node n05's sound sensor model and unit.
- [ ] Resolve Node n06's duplicate CO2 measurement proposal.
- [ ] Confirm the exact elevator monitored by Group 3.
- [ ] Confirm the vibration measurement unit for Node n07.
- [ ] Confirm the final temperature/humidity sensor for Node n09.
- [ ] Confirm the monitored seat designation for Node n11.
- [ ] Collect complete Node n13–n15 details from Group 5.
- [ ] Confirm the outdoor sensor locations for Group 6.
- [ ] Assign approved MQTT topics to every registered data point.
- [ ] Check data uniqueness with Block 1.
- [ ] Obtain instructor approval for the finalized registry.

---

## 9. Registry Status

**Current Status:** Draft — Pending Completion and Approval

**Registry Freeze:** November 24, 2026

This document will be updated as the proposed sensors, locations, data measurements, and MQTT topics are finalized.
