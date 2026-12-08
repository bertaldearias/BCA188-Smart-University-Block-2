# Group 5 — Smart Restroom

This folder contains the Arduino ESP32 firmware and documentation for the Smart Restroom subsystem.

## Proposed Nodes

### Node 13 — Kerby
- **Node Name:** Restroom Temperature Monitoring
- **Sensor:** DHT11 Temperature and Humidity Sensor
- **Data Collected:** Temperature (°C)
- **Purpose:** Monitors temperature changes inside the restroom and identifies periods when the temperature becomes unusually high. The          readings can help assess environmental conditions and ventilation.

### Node 14 —  Karle
- **Node Name:** Restroom Humidity Monitoring
- **Sensor:** DHT11 Temperature and Humidity Sensor
- **Data Collected:** Relative Humidity (%)
- **Purpose:** Monitors humidity levels inside the restroom and identifies periods when humidity becomes unusually high. The readings can       help assess ventilation and maintenance conditions.

### Node 15 — Vincent
- **Node Name:** Restroom Air Quality Monitoring
- **Sensor:** MQ-137 Gas Sensor
- **Data Collected:** Raw analog sensor readings
- **Purpose:** Monitors changes in gas-sensing readings and identifies unusual values that may indicate a need for better ventilation or further inspection.

## Overall Objective

To design and develop an IoT-based Smart Restroom Monitoring System that collects and displays real-time information about selected restroom environmental and facility conditions within the College of Computer Studies.

The subsystem aims to support cleanliness, maintenance, and efficient facility management while protecting restroom users' privacy.

## Responsibilities

- Develop and program three ESP32 nodes using Arduino IDE.
- Collect unique sensor measurements based on the approved data registry.
- Publish sensor readings to authorized MQTT topics.
- Coordinate with the Integration Team to ensure successful data transmission.
- Test and document each node's functionality.

## Privacy and Security

- Do not collect photographs, video, voice recordings, or personal information from restroom users.
- Do not install sensors that could monitor private activities.
- Install sensors only in approved and appropriate locations.
- Follow the security, privacy, and ethical requirements of the BCA188 Final Project.

## Development Status

**Status:** Proposed — Pending Final Node Details, Implementation, and Testing

Specific sensors, measurements, and monitoring locations will be added once the group's proposal is finalized and approved.
