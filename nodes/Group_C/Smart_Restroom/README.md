# Group 5 — Smart Restroom

This folder contains the ESP32 Arduino firmware and documentation for the Smart Restroom Monitoring System.

---

## 1. Subsystem Overview

The Smart Restroom Monitoring System is an IoT-based subsystem designed to monitor selected environmental conditions inside the comfort rooms of the MSU-IIT College of Computer Studies.

It uses an ESP32-based monitoring system equipped with environmental sensors to collect sensor readings and transmit data through the instructor-managed MQTT broker to the centralized Smart CCS dashboard.

The system also includes a local OLED display, warning LED, and passive buzzer to provide monitoring information and alert-related functionality.

### Monitored Environmental Parameters

#### Temperature
- Sensor: DHT11 Temperature and Humidity Sensor
- Measurement: Air temperature (°C)

#### Relative Humidity
- Sensor: DHT11 Temperature and Humidity Sensor
- Measurement: Relative humidity (%RH)

#### Gas Sensor Readings
- Sensor: MQ-137 Gas Sensor
- Measurement: Raw analog-to-digital converter (ADC) readings

**MQ-137 Measurement Limitation:** The system currently records raw ADC values only. Actual ammonia concentration in parts per million (PPM) cannot be determined without proper sensor calibration and a validated conversion formula.

---

## 2. Implemented Node

### Node 03

**Node Name:** Smart Restroom Environmental Monitoring System

**Microcontroller:** ESP32 DevKit V1

**Installation Location:** CCS Restroom, MSU-IIT

**Development Environment:** Arduino IDE

**Communication Protocol:** MQTT over TLS

---

## 3. Overall Objective

To design and develop an IoT-based Smart Restroom Monitoring System that collects and displays environmental information, including temperature, relative humidity, and raw gas sensor readings, within the College of Computer Studies.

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

    DASH --> READINGS["Environmental Sensor Readings"]

    classDef node fill:#263f66,color:#ffffff,stroke:#1b2d49,stroke-width:2px;
    classDef sensor fill:#dce8f7,color:#263f66,stroke:#7898c5,stroke-width:1.5px;
    classDef output fill:#fce8d5,color:#7a3e12,stroke:#d99a55;
    classDef system fill:#d9e6d2,color:#263f66,stroke:#8ba77c;

    class NODE node;
    class DHT,MQ137 sensor;
    class OLED,LED,BUZZER output;
    class PROCESS,WIFI,MQTT,DASH,READINGS system;
```

The ESP32 firmware collects sensor readings and processes the data before publishing it through MQTT to the instructor-managed broker.

The prototype also integrates an OLED display, warning LED, and passive buzzer for local monitoring and alert-related functions.

---

## 5. Data Collection and MQTT Communication

The ESP32 uses Wi-Fi to connect to the instructor-managed MQTT broker. The PubSubClient library handles MQTT communication, while WiFiClientSecure provides the encrypted connection.

The firmware currently follows these collection intervals:

| Activity | Interval |
|---|---|
| Initial sensor reading | Immediately after the first successful MQTT connection |
| Sensor data collection | Every 1 minute |
| Average calculation | Every 10 minutes |
| Current sensor data publishing | After each valid sensor reading |
| Average data publishing | After each averaging period |

The system collects temperature, humidity, and MQ-137 raw ADC readings.

The ESP32 calculates the average of the collected readings over each 10-minute period. Both individual readings and calculated averages are published separately through MQTT.

The firmware also includes:
- Wi-Fi connection and reconnection handling.
- MQTT connection and reconnection handling.
- Network time synchronization using NTP.
- Local accumulation of readings during temporary MQTT disconnections after sampling has started.

### MQTT Topics

The current prototype uses the following MQTT topic structure:

#### Current Sensor Readings

##### Temperature
```text
bca188/blockb/test/n03/temperature
```

##### Humidity
```text
bca188/blockb/test/n03/humidity
```

##### MQ-137 Raw ADC
```text
bca188/blockb/test/n03/gas/raw
```

#### 10-Minute Average Topics

##### Average Temperature
```text
bca188/blockb/test/n03/temperature/average
```

##### Average Humidity
```text
bca188/blockb/test/n03/humidity/average
```

##### Average MQ-137 Raw ADC
```text
bca188/blockb/test/n03/gas/raw/average
```

**Note:** The current firmware publishes raw MQ-137 ADC readings only. Gas sensor voltage and ammonia PPM values are not published.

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

## 7. Hardware Pin Configuration

| Component | ESP32 GPIO |
|---|---|
| DHT11 Data | GPIO 4 |
| MQ-137 Analog Output (through voltage divider) | GPIO 34 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| Buzzer Control | GPIO 25 |
| Warning LED | GPIO 26 |

The MQ-137 analog output is connected through a resistor voltage divider to protect the ESP32 ADC input from potentially excessive voltage.

The ESP32 uses 12-bit ADC resolution for reading the MQ-137 analog signal.

---

## 8. Local Monitoring and Alert System

The prototype includes local components that provide feedback inside the monitored area.

- **OLED Display:** Displays current temperature, humidity, and MQ-137 raw ADC readings. It also indicates that ammonia measurement is not calibrated.
- **Warning LED:** Provides a visual warning when a validated alert condition is reached.
- **Passive Buzzer:** Provides an audible warning when a validated alert condition is reached.

### Ammonia Alert Configuration

The firmware includes a provisional ammonia warning reference of 25 ppm.

However, the MQ-137 is not yet calibrated, and its PPM conversion has not been validated. The ammonia alert logic therefore remains disabled.

The current firmware also performs a startup self-test of the warning LED and buzzer to check their basic operation.

The 25 ppm reference is not a validated instantaneous restroom alarm threshold. Calibration and testing are required before it can be used for actual gas-level warnings.

---

## 9. Sensor Installation Considerations

- Install the DHT11 in an appropriate indoor location with sufficient airflow and protection from direct water contact.
- Position the MQ-137 where it can sample restroom air without direct exposure to water or excessive moisture.
- Allow the MQ-137 sufficient warm-up time before using its readings for monitoring.
- Use a suitable power supply for the MQ-137 heater.
- Ensure the MQ-137 analog output does not exceed the ESP32's 3.3V input limit.
- Place the OLED display where authorized maintenance personnel can easily view it.
- Secure the ESP32, wiring, and other electronic components inside an appropriate protective enclosure.
- Obtain permission before installing the monitoring hardware in the selected restroom area.

---

## 10. Limitations

- The DHT11 provides basic temperature and humidity measurements and has limited accuracy compared with more advanced environmental sensors.
- MQ-137 raw ADC readings are not direct ammonia concentration measurements.
- Proper calibration is required before converting MQ-137 readings into meaningful ammonia PPM values.
- MQ-137 readings may vary depending on warm-up time, environmental conditions, sensor characteristics, and power stability.
- The ammonia alert logic remains disabled until calibration and validation are completed.
- The system monitors selected environmental conditions and does not independently determine overall restroom cleanliness.
- MQTT communication depends on Wi-Fi connectivity and broker availability.
- The current prototype uses encrypted MQTT communication but does not verify the broker certificate because the firmware uses `setInsecure()`.
- The subsystem is intended for educational monitoring and is not a certified environmental safety or gas detection system.

---

## 11. Data Registry

Monitored measurements are recorded in the repository's [data_registry.csv](../../data_registry.csv).

The current node collects:
- Temperature readings in degrees Celsius.
- Relative humidity readings in percent.
- MQ-137 raw ADC readings.

Individual readings are collected every minute, while average values are calculated and published every 10 minutes.

Final sensor assignments, installation locations, MQTT topics, and measurement intervals will follow the approved project requirements.

---

## 12. Responsibilities

- Develop and program ESP32 nodes using Arduino IDE.
- Collect environmental measurements according to the approved data registry.
- Publish sensor readings using the required MQTT data format.
- Implement Wi-Fi and MQTT connection and reconnection handling.
- Implement scheduled one-minute sensor readings.
- Calculate and publish 10-minute average readings.
- Integrate local monitoring components, including the OLED display, warning LED, and buzzer.
- Coordinate with the Integration Team to ensure successful dashboard integration.
- Test sensor readings, verify MQTT communication, and document the results.

---

## 13. Privacy and Security

- Do not collect photographs, video, voice recordings, or personal information from restroom users.
- Do not install sensors that could monitor private activities.
- Install monitoring hardware only in approved and appropriate locations.
- Protect MQTT credentials and Wi-Fi passwords from public exposure.
- Keep credentials in the local `secrets.h` configuration file and do not include them in public documentation or repositories.
- Follow the security, privacy, and ethical requirements of the BCA188 Final Project.

---

## 14. Development Status

**Status:** Prototype Implementation and Testing

The ESP32 prototype successfully connects to Wi-Fi and the instructor-managed MQTT broker. The DHT11 provides temperature and humidity readings, which are published through MQTT.

The OLED display has been initialized and displays the current temperature, humidity, and MQ-137 raw ADC reading.

The MQ-137 currently provides raw ADC readings for observation. Its readings are still undergoing testing, and proper calibration is required before actual ammonia concentration can be determined.

The firmware currently supports:
- One-minute sensor data collection.
- MQTT publishing of current temperature, humidity, and raw MQ-137 ADC readings.
- Ten-minute average calculations and MQTT publishing.
- NTP time synchronization.
- Wi-Fi and MQTT reconnection handling.
- OLED monitoring.
- Startup testing of the warning LED and buzzer.

Ammonia PPM conversion and validated ammonia threshold alerts remain future development tasks.

Further testing is required to evaluate sensor stability, long-term data collection, and the reliability of the complete monitoring system.
