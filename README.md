# BCA188 — Smart University System (Block 2)

## SMART CCS
### Integrated IoT-Based Monitoring System

**Course:** BCA188  
**Institution:** Mindanao State University – Iligan Institute of Technology  
**Project Scope:** College of Computer Studies (CCS)  
**Development Team:** BCA188 Block 2  
**Project Status:** In Development

---

## 1. Project Overview

Smart CCS is an IoT-based Smart University System project that aims to monitor selected environmental and facility conditions within the College of Computer Studies at MSU-IIT.

The system integrates 18 proposed ESP32 nodes across six subsystems. These nodes will collect unique sensor measurements and transmit data through the instructor-managed MQTT broker to a centralized Smart CCS dashboard.

The project aims to provide useful real-time information, support campus monitoring, and assist students and university personnel in making informed decisions.

## 2. Proposed Subsystems and Campus Problems

### Group 1 — Smart Laboratory Monitoring System

**Location:** CCS Embedded Laboratory

**Problem:** Laboratory users may experience uncomfortable temperatures, changing humidity, excessive noise, or periods of activity that are difficult to monitor continuously.

**Proposed Solution:** Develop an IoT-based laboratory monitoring system that provides real-time information about temperature, humidity, motion detection, and ambient noise.

**Sensors:**
- DHT22 — Temperature and relative humidity
- HC-SR501 PIR — Movement detection
- MAX4466 — Relative sound level

**Beneficiaries:** Students, instructors, and laboratory personnel.

### Group 2 — Smart Classroom

**Location:** To be confirmed

**Problem:** To be confirmed based on the group's proposal.

**Proposed Solution:** To be confirmed.

**Sensors:** To be confirmed.

**Beneficiaries:** To be confirmed.

### Group 3 — Smart CCS Facilities

**Location:** To be confirmed

**Problem:** To be confirmed based on the group's proposal.

**Proposed Solution:** To be confirmed.

**Sensors:** To be confirmed.

**Beneficiaries:** To be confirmed.

### Group 4 — Smart Student Study Area

**Location:** CCS 4th Floor, Left Wing — Open Study Area

**Problem:** Students may have difficulty identifying available seats and determining whether environmental conditions are suitable for studying.

**Proposed Solution:** Monitor seat availability, ambient noise, temperature, and humidity to provide students with real-time information about the study area.

**Sensors:**
- MAX4466 — Relative sound level
- HC-SR04 and HC-SR501 PIR — Estimated seat occupancy and movement
- DHT22 — Temperature and relative humidity

**Beneficiaries:** Students using the CCS open study area.

### Group 5 — Smart Restroom

**Location:** To be confirmed

**Problem:** To be confirmed based on the group's proposal.

**Proposed Solution:** Monitor selected restroom facility and environmental conditions while respecting users' privacy.

**Sensors:** To be confirmed.

**Beneficiaries:** Students, university personnel, and maintenance staff.

### Group 6 — Smart Campus Weather Monitoring System

**Location:** Selected outdoor area near CCS (exact location to be confirmed)

**Problem:** Students and university personnel may lack easily accessible, location-specific information about outdoor environmental conditions near CCS.

**Proposed Solution:** Develop an outdoor monitoring system that displays real-time light intensity, rain detection status, air temperature, and humidity.

**Sensors:**
- BH1750 — Outdoor light intensity
- YL-83 — Rain sensor wet/dry status
- SHT31 — Outdoor air temperature and relative humidity

**Beneficiaries:** Students, instructors, university personnel, and other campus users.

---

## 3. System Architecture

```text
              SMART CCS — BLOCK 2
                   18 ESP32 Nodes
                         |
          +--------------+--------------+
          |              |              |
       Group 1        Group 2        Group 3
       n01–n03        n04–n06        n07–n09
          |              |              |
          +--------------+--------------+
                         |
          +--------------+--------------+
          |              |              |
       Group 4        Group 5        Group 6
       n10–n12        n13–n15        n16–n18
          |              |              |
          +--------------+--------------+
                         |
                         v
                   Wi-Fi Network
                         |
                         v
               Instructor MQTT Broker
             (Authorized Block 2 Topics)
                         |
                         v
               Smart CCS Dashboard
                         |
                         v
              Real-Time Sensor Data
               and Node Status
```

### Communication Workflow

1. Each ESP32 node collects data from its assigned sensor or sensors.
2. Each node connects to Wi-Fi and the instructor-managed MQTT broker.
3. Sensor readings are published to authorized Block 2 MQTT topics.
4. The centralized dashboard subscribes to the appropriate topics through MQTT over WebSockets.
5. The dashboard displays live sensor readings and node connection status.

Block 1 and Block 2 use separate credentials and restricted MQTT topic trees.

---

## 4. Proposed ESP32 Node List

| Node ID | Owner | Monitoring Function | Sensor |
|---|---|---|---|
| n01 | Reuyan | Laboratory Temperature and Humidity | DHT22 |
| n02 | Enad | Laboratory Activity Detection | HC-SR501 PIR |
| n03 | Redelosa | Laboratory Noise Monitoring | MAX4466 |
| n04 | TBD | Smart Classroom Node 1 | TBD |
| n05 | TBD | Smart Classroom Node 2 | TBD |
| n06 | TBD | Smart Classroom Node 3 | TBD |
| n07 | TBD | Smart CCS Facilities Node 1 | TBD |
| n08 | TBD | Smart CCS Facilities Node 2 | TBD |
| n09 | TBD | Smart CCS Facilities Node 3 | TBD |
| n10 | Gallarde | Study Area Noise Monitoring | MAX4466 |
| n11 | Martin | Study Area Seat Availability | HC-SR04 and HC-SR501 |
| n12 | Cobrado | Study Area Temperature and Humidity | DHT22 |
| n13 | TBD | Smart Restroom Node 1 | TBD |
| n14 | TBD | Smart Restroom Node 2 | TBD |
| n15 | TBD | Smart Restroom Node 3 | TBD |
| n16 | Arias | Outdoor Light Intensity Monitoring | BH1750 |
| n17 | William | Rain Detection Monitoring | YL-83 |
| n18 | Nashema | Outdoor Temperature and Humidity | SHT31 |

Each node may contribute multiple measurements to the data registry.

For detailed measurements, locations, units, and MQTT topics, see [DATA_REGISTRY.md](DATA_REGISTRY.md).

---

## 5. Installation and Setup Instructions

**Status:** Preliminary instructions — full setup will be finalized after implementation.

### Requirements

- ESP32 development boards
- Assigned sensors for each node
- Arduino IDE with ESP32 board support
- Required Arduino libraries
- Wi-Fi access
- Instructor-provided MQTT broker details and authorized Block 2 credentials
- A browser for viewing the dashboard

### ESP32 Node Setup

1. Open the assigned Arduino sketch from the `nodes/` directory.
2. Install the required libraries in Arduino IDE.
3. Create a local `secrets.h` file using the provided `secrets.example.h` template.
4. Enter the Wi-Fi and Block 2 MQTT configuration locally.
5. Configure the approved MQTT topics and node client ID.
6. Select the correct ESP32 board and port.
7. Compile and upload the sketch.
8. Open Serial Monitor at 115200 baud.
9. Verify successful connection and publishing.

### Dashboard Setup

Dashboard installation and startup instructions will be added after the framework and implementation are finalized.

### Security Reminder

Never upload actual Wi-Fi passwords or MQTT credentials to GitHub. The `secrets.h` file must remain excluded through `.gitignore`.

---

## 6. Team Members and Roles

### Project Lead

**Arias**

Responsible for coordinating the project, managing group responsibilities, monitoring progress, and ensuring that deliverables are completed.

### Integration Team

**Group 1 — MQTT Integration**

Responsible for coordinating MQTT topics, node IDs, data formats, and communication between the ESP32 nodes and the broker.

**Group 2 — System Integration**

Responsible for coordinating the integration of the ESP32 nodes with the centralized Smart CCS dashboard and assisting with connection troubleshooting.

### Dashboard Team

**Members:** To be assigned

Responsible for developing and maintaining the centralized dashboard displaying live sensor readings and connection status.

### Testing and Documentation Team

**Members:** To be assigned

Responsible for coordinating tests, recording results and issues, maintaining project documentation, and reviewing security and privacy requirements with node developers.

### Subsystem Development Teams

Each of the six groups is responsible for implementing and testing its three assigned ESP32 nodes.

All students are expected to contribute to the project through firmware development, dashboard development, integration, testing, or documentation.

---

## 7. Project Schedule

| Date | Deliverable |
|---|---|
| November 17, 2026 | Project Pitch and MQTT Test Node |
| November 24, 2026 | Node Publishing, Registry Freeze, and Dashboard Skeleton |
| December 1, 2026 | Full Integration, Testing, and Security Review |
| December 8, 2026 | Final Presentation and Live Demonstration |

---

## 8. Project Documentation

- [DATA_REGISTRY.md](DATA_REGISTRY.md) — Proposed data points and MQTT topics
- [SECURITY.md](SECURITY.md) — Security and ethics checklist
- [TESTING.md](TESTING.md) — Test procedures, results, and issues
- [nodes/](nodes/) — ESP32 Arduino firmware and subsystem documentation
- [dashboard/](dashboard/) — Centralized dashboard source and documentation
- [slides/](slides/) — Project presentation materials

---

## 9. Security, Privacy, and Ethics

The system will follow the security and privacy requirements established for the BCA188 Final Project.

- Protect Wi-Fi and MQTT credentials.
- Use unique MQTT client IDs and authorized topics.
- Implement connection status monitoring and reconnection handling.
- Validate incoming commands when applicable.
- Handle invalid sensor readings safely.
- Avoid collecting personally identifiable information.
- Do not record private conversations, images, or videos.
- Obtain appropriate permission for sensor installation.
- Respect restroom users' privacy.

Compliance will be reviewed and documented in `SECURITY.md`.

---

## 10. Credits and References

**Developed by:** BCA188 Block 2 Students  
**Institution:** Mindanao State University – Iligan Institute of Technology

**Project Guidance:** BCA188 Course Instructor

References for sensor libraries, hardware documentation, and other third-party resources will be added as the implementation progresses.

---

## 11. AI Assistance Disclosure

AI tools, including ChatGPT, were used to assist with project planning, GitHub organization, and drafting documentation.

Any AI-assisted source code and technical content must be reviewed, tested, and verified by the student contributors before inclusion in the final implementation.

---

## 12. Current Development Status

**Project Status:** In Development

The proposed subsystems and registered measurements are subject to final approval.

Firmware, MQTT integration, dashboard functionality, and system testing will be documented as implementation progresses.
