# Group C — Smart Restroom

This folder contains the ESP32 Arduino firmware and documentation for the Smart Restroom Monitoring System.

---

## 1. Subsystem Overview

The Smart Restroom Monitoring System is an IoT-based subsystem designed to monitor selected environmental conditions inside the comfort rooms of the MSU-IIT College of Computer Studies.

It uses an ESP32-based monitoring system equipped with environmental sensors to collect real-time data and transmit readings through the instructor-managed MQTT broker to the centralized Smart CCS dashboard.

The system also includes a local OLED display and warning indicators to provide immediate feedback about monitored conditions.

### Monitored Environmental Parameters

#### Temperature
- Sensor: DHT11 Temperature and Humidity Sensor
- Measurement: Air temperature (°C)

#### Relative Humidity
- Sensor: DHT11 Temperature and Humidity Sensor
- Measurement: Relative humidity (%RH)

#### Gas Sensor Readings
- Sensor: MQ-137 Gas Sensor
- Measurements:
  - Raw analog sensor readings
  - Sensor output voltage (V)

These measurements provide information about indoor environmental conditions and changes that may require further inspection or improved ventilation.

---

## 2. Implemented Node

### Node 03

**Node Name:** Smart Restroom Environmental Monitoring System

**Microcontroller:** ESP32 DevKit V1

**Installation Location:** CCS Restroom, MSU-IIT

---

## 3. Overall Objective

To design and develop an IoT-based Smart Restroom Monitoring System that collects and displays real-time environmental information, including temperature, relative humidity, and gas sensor readings, within the College of Computer Studies.

The subsystem aims to support restroom cleanliness, maintenance, and efficient facility management while protecting the privacy and safety of restroom users.

---

## 4. System Architecture

### Node 03 — Smart Restroom

```mermaid
flowchart TD
    NODE["ESP32 DevKit V1"]

    NODE --> DHT["DHT11 Temperature and Humidity Sensor"]
    NODE --> MQ137["MQ-137 Gas Sensor"]
    NODE --> OLED["OLED Display"]
    NODE --> LED["Warning LED"]
    NODE --> BUZZER["Passive Buzzer"]

    DHT --> PROCESS["Sensor Data Processing"]
    MQ137 --> PROCESS

    PROCESS --> OLED
    PROCESS --> LED
    PROCESS --> BUZZER

    PROCESS --> WIFI["Wi-Fi Connection"]
    WIFI --> MQTT["Instructor MQTT Broker"]
    MQTT --> DASH["Smart CCS Central Dashboard"]

    DASH --> READINGS["Real-Time Environmental Readings"]

    classDef node fill:#263f66,color:#ffffff,stroke:#1b2d49,stroke-width:2px;
    classDef sensor fill:#dce8f7,color:#263f66,stroke:#7898c5,stroke-width:1.5px;
    classDef output fill:#fce8d5,color:#7a3e12,stroke:#d99a55;
    classDef system fill:#d9e6d2,color:#263f66,stroke:#8ba77c;

    class NODE node;
    class DHT,MQ137 sensor;
    class OLED,LED,BUZZER output;
    class PROCESS,WIFI,MQTT,DASH,READINGS system;
```

The ESP32 firmware uses MQTT to publish sensor readings to the authorized Block 2 topics.

The prototype also integrates an OLED display, warning LED, and buzzer for local monitoring and alerts.

---

## 5. Data Collection and MQTT Communication

- Temperature readings are published in degrees Celsius (°C).
- Humidity readings are published as relative humidity (%RH).
- MQ-137 readings are published as raw analog values and sensor output voltage.
- Sensor readings are scheduled at 10-minute intervals.
- Hourly averages are calculated using up to six readings per hour.
- MQTT communication is used to transmit sensor data to the instructor-managed broker.
- The ESP32 uses Wi-Fi and network time synchronization to support scheduled readings and timestamps.
- The system includes Wi-Fi and MQTT reconnection handling.

### MQTT Topics

The current prototype uses the following MQTT topic structure:

#### Temperature

```text
bca188/blockb/test/n03/temperature
```

#### Humidity

```text
bca188/blockb/test/n03/humidity
```

#### Gas Sensor

```text
bca188/blockb/test/n03/gas/raw
bca188/blockb/test/n03/gas/voltage
```

#### Hourly Average Topics

```text
bca188/blockb/test/n03/temperature/average
bca188/blockb/test/n03/humidity/average
bca188/blockb/test/n03/gas/average
```

The MQTT topics follow the current prototype configuration. Final topic assignments will follow the approved project data registry.

---

## 6. Hardware Components

- ESP32 DevKit V1
- DHT11 Temperature and Humidity Sensor
- MQ-137 Gas Sensor
- 0.96-inch 128×64 SSD1306 OLED Display
- Passive Buzzer
- Warning LED
- 2N2222 NPN Transistor
- 1kΩ Resistors
- 10kΩ Resistors
- Connecting wires

---

## 7. Local Monitoring and Alert System

The prototype includes local components that provide feedback inside the monitored area.

- **OLED Display:** Displays sensor readings and monitoring information.
- **Warning LED:** Provides a visual indication when configured alert conditions are reached.
- **Passive Buzzer:** Provides an audible warning when configured alert conditions are reached.

Alert thresholds will be configured and validated through sensor testing.

---

## 8. Sensor Installation Considerations

- Install the DHT11 in an appropriate indoor location with sufficient airflow and protection from direct water contact.
- Position the MQ-137 where it can sample restroom air without direct exposure to water or excessive moisture.
- Allow the MQ-137 sufficient warm-up time before using its readings for monitoring.
- Use a suitable power supply for the MQ-137 heater.
- Ensure the MQ-137 analog output does not exceed the ESP32's 3.3V input limit.
- Place the OLED display where authorized maintenance personnel can easily view it.
- Secure the ESP32, wiring, and other electronic components inside an appropriate protective enclosure.
- Obtain permission before installing the monitoring hardware in the selected restroom area.

---

## 9. Limitations

- The DHT11 provides basic temperature and humidity measurements and has limited accuracy compared with more advanced environmental sensors.
- The MQ-137 raw analog reading is not a direct ammonia concentration measurement. Calibration is required before converting sensor readings into meaningful gas concentration values.
- MQ-137 readings may vary depending on warm-up time, environmental conditions, and sensor calibration.
- The system monitors selected environmental conditions and does not independently determine overall restroom cleanliness.
- The subsystem is intended for educational monitoring and is not a certified environmental safety or gas detection system.

---

## 10. Data Registry

Monitored measurements are recorded in the repository's [data_registry.csv](../../data_registry.csv).

Final sensor assignments, installation locations, MQTT topics, and measurement intervals will follow the approved project requirements.

---

## 11. Responsibilities

- Develop and program ESP32 nodes using Arduino IDE.
- Collect environmental measurements according to the approved data registry.
- Publish sensor readings using the required MQTT data format.
- Implement Wi-Fi and MQTT connection and reconnection handling.
- Implement scheduled sensor readings and hourly average calculations.
- Integrate local monitoring components, including the OLED display, warning LED, and buzzer.
- Coordinate with the Integration Team to ensure successful dashboard integration.
- Test sensor readings, verify MQTT communication, and document the results.

---

## 12. Privacy and Security

- Do not collect photographs, video, voice recordings, or personal information from restroom users.
- Do not install sensors that could monitor private activities.
- Install monitoring hardware only in approved and appropriate locations.
- Protect MQTT credentials and Wi-Fi passwords from public exposure.
- Follow the security, privacy, and ethical requirements of the BCA188 Final Project.

---

## 13. Development Status

**Status:** Prototype Implementation and Testing

The ESP32 prototype has successfully connected to Wi-Fi and the instructor-managed MQTT broker. Initial DHT11 temperature and humidity readings have also been successfully published to MQTT.

The OLED display has initialized successfully. The MQ-137 currently returns zero analog readings and requires further troubleshooting. Local warning functions, scheduled sampling, hourly average calculations, and complete system integration are still undergoing testing and validation.
