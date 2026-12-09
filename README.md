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

The system integrates 4 proposed ESP32 nodes across 4 subsystems. These nodes will collect unique sensor measurements and transmit data through the instructor-managed MQTT broker to a centralized Smart CCS dashboard.

The project aims to provide useful real-time information, support campus monitoring, and assist students and university personnel in making informed decisions.

## 2. Proposed Subsystems and Campus Problems

### Group A — Smart Laboratory

**Location:** CCS Embedded Laboratory

#### Problem
Potential fire-related hazards and changing environmental conditions in the laboratory may go unnoticed without continuous monitoring.

#### Proposed Solution
Develop an IoT-based laboratory monitoring system that detects smoke and combustible gases while monitoring temperature and humidity in real time.

#### Sensors
- MQ-2 — Smoke and combustible gas detection
- DHT22 — Temperature and relative humidity

#### Beneficiaries
- Students
- Instructors
- Laboratory personnel

---
### Group B — Smart Classroom

**Location:** CCS 3D Classroom

#### Problem
The classroom environment may affect students' comfort, concentration, and learning experience. However, environmental conditions such as temperature, humidity, air quality, carbon dioxide concentration, and noise levels may not be consistently monitored.

#### Proposed Solution
Develop an IoT-based Smart Classroom Monitoring System using ESP32 and environmental sensors to monitor classroom conditions. The system will collect sensor readings, display environmental data through a dashboard, and provide alerts when readings exceed predefined thresholds.

#### Sensors
- DHT11 — Temperature and humidity monitoring
- MQ-2 — Gas and smoke detection
- SCD40 — Carbon dioxide (CO₂) monitoring

#### Beneficiaries
- Students
- Teachers
- School administrators

---
### Group C — Smart Restroom

**Location:** CCS Restroom, MSU-IIT

#### Problem
Environmental conditions inside the restroom, such as temperature, humidity, and gas levels, may go unnoticed without continuous monitoring, making it harder to maintain cleanliness and ventilation.

#### Proposed Solution
Develop an IoT-based Smart Restroom Monitoring System using an ESP32 DevKit V1 and environmental sensors to monitor temperature, relative humidity, and gas sensor readings while respecting users' privacy. Readings are transmitted through the instructor-managed MQTT broker to the centralized Smart CCS dashboard, with a local OLED display and warning indicators for immediate feedback.

#### Sensors
- DHT11 — Temperature and relative humidity
- MQ-137 — Gas sensor readings (raw analog value and output voltage)

#### Beneficiaries
- Students
- University personnel
- Maintenance staff

---
### Group D — Smart Campus Weather

**Location:** CCS Hallway

#### Problem
Students and university personnel may lack easily accessible, location-specific information about outdoor environmental conditions near CCS.

#### Proposed Solution
Develop an outdoor monitoring system that displays real-time light intensity, rain detection status, air temperature, and humidity.

#### Sensors
- BH1750 — Outdoor light intensity
- YL-83 — Rain sensor wet/dry status
- SHT31 — Outdoor air temperature and relative humidity

#### Beneficiaries
- Students
- Instructors
- University personnel
- Other campus users

---

## 3. System Architecture


## System Architecture

The system consists of four smart subsystems: Smart Laboratory, Smart Classroom, Smart Restroom, and Smart Weather System. Each subsystem collects environmental data using its assigned sensors and sends the readings through the Wi-Fi network.

The data is published to the Instructor MQTT Broker using MQTT. The Smart CCS Dashboard subscribes to the broker through MQTT over WebSockets to display live sensor readings and the status of each node.

```mermaid
flowchart TB
    subgraph SUBSYSTEMS["Smart IoT Subsystems"]
        direction LR

        LAB["N01<br/>SMART LABORATORY<br/><br/>MQ-2 Gas Sensor<br/>DHT22 Temperature & Humidity"]

        CLASS["N02<br/>SMART CLASSROOM<br/><br/>MQ-2 Gas Sensor<br/>DHT22 Temperature & Humidity"]

        REST["N03<br/>SMART RESTROOM<br/><br/>MQ-135 Air Quality Sensor<br/>DHT11 Temperature & Humidity"]

        WEATHER["N04<br/>SMART WEATHER SYSTEM<br/><br/>BMP175 Pressure Sensor<br/>SHT31 Temperature & Humidity"]
    end

    LAB --> WIFI
    CLASS --> WIFI
    REST --> WIFI
    WEATHER --> WIFI

    WIFI["Wi-Fi Network"]

    WIFI -->|Publish| BROKER["INSTRUCTOR MQTT BROKER<br/>Authorized Block 2 Topics"]

    BROKER -->|Subscribe via MQTT over WebSockets| DASHBOARD["SMART CCS DASHBOARD<br/>Live Readings, Node Status"]

    classDef subsystem fill:#2d4268,stroke:#dce8f7,color:#ffffff,stroke-width:2px;
    classDef network fill:#f4f7ed,stroke:#dce8f7,color:#2d4268,stroke-width:2px;
    classDef broker fill:#a9c1e8,stroke:#dce8f7,color:#2d4268,stroke-width:2px;
    classDef dashboard fill:#a9c1e8,stroke:#dce8f7,color:#2d4268,stroke-width:2px;

    class LAB,CLASS,REST,WEATHER subsystem;
    class WIFI network;
    class BROKER broker;
    class DASHBOARD dashboard;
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

| Node | Sensor | Purpose |
|---|---|---|
| n01 | MQ-2 | Monitor smoke and combustible gas levels to detect potential fire-related hazards |
| n01 | DHT22 | Monitor laboratory temperature |
| n01 | DHT22 | Monitor laboratory humidity |
| n02 | DHT11 | Monitor classroom relative humidity |
| n02 | DHT11 | Monitor classroom temperature |
| n02 | SCD40 | Monitor CO2 concentration as an indicator of ventilation conditions |
| n02 | MQ-2 | Monitor flammable gases and carbon monoxide |
| n03 | DHT11 | Monitor restroom temperature and detect unusually high temperatures |
| n03 | DHT11 | Monitor restroom humidity and detect high humidity levels |
| n03 | MQ-137 | Monitor gas sensor readings and output voltage |
| n04 | BH1750 | Monitor changes in outdoor brightness |
| n04 | SHT31 | Monitor outdoor air temperature |
| n04 | SHT31 | Monitor outdoor relative humidity |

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

The Smart CCS Dashboard is completed and serves as the central monitoring interface for real-time sensor data from the four IoT subsystems. It receives data through the MQTT broker and displays sensor readings and node status in one place.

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

**Developer:** Quitoriano

Responsible for developing and maintaining the centralized dashboard displaying live sensor readings and connection status.

### Testing Team

**Members:** Martin, Cobrado, Gallarde

Responsible for coordinating tests, recording results and issues, and reviewing security and privacy requirements with node developers.

### Documentation Team

**Members:** Antonio, Guinoo, Estores

Responsible for maintaining project documentation.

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

## 8. Results and Demonstration

### Demonstration

[Watch the Smart CCS Final Demonstration](https://drive.google.com/drive/folders/1es1HEfNgTeMmCX-sv3RehuSbHDlXgog-?usp=drive_link)

### Dashboard 

[View the Smart CCS Dashboard Screenshots](https://drive.google.com/drive/folders/1Boj0fabMXq4zmBzjnFSCnfblWfcsxINA?usp=drive_link)

### Node Results

| Node | Subsystem | Measurements | Status |
|---|---|---|---|
| n01 | Smart Laboratory | Smoke/gas, temperature, humidity | Completed |
| n02 | Smart Classroom | Temperature, humidity, gas, CO₂ | Completed |
| n03 | Smart Restroom | Temperature, humidity, gas | Completed |
| n04 | Smart Campus Weather | Light, rain, temperature, humidity | Completed |

Detailed test procedures and results are in [TESTING.md](TESTING.md).

---

## 9. Project Documentation

- [DATA_REGISTRY.md](DATA_REGISTRY.md) — Proposed data points and MQTT topics
- [SECURITY.md](SECURITY.md) — Security and ethics checklist
- [TESTING.md](TESTING.md) — Test procedures, results, and issues
- [nodes/](nodes/) — ESP32 Arduino firmware and subsystem documentation
- [dashboard/](dashboard/) — Centralized dashboard source and documentation
- [slides/](slides/) — Project presentation materials

---

## 10. Security, Privacy, and Ethics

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

## 11. Credits and References

**Developed by:** BCA188 Block 2 Students  
**Institution:** Mindanao State University – Iligan Institute of Technology

**Project Guidance:** BCA188 Course Instructor

References for sensor libraries, hardware documentation, and other third-party resources will be added as the implementation progresses.

---

## 12. AI Assistance Disclosure

AI tools, including ChatGPT, were used to assist with project planning, GitHub organization, and drafting documentation.

Any AI-assisted source code and technical content must be reviewed, tested, and verified by the student contributors before inclusion in the final implementation.

---

## 13. Current Development Status

**Project Status:** In Development

The proposed subsystems and registered measurements are subject to final approval.

Firmware, MQTT integration, dashboard functionality, and system testing will be documented as implementation progresses.
