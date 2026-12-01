**Smart Laboratory Monitoring System**

Project Overview

The **Smart Laboratory Monitoring System** is an IoT-based project designed to monitor the environmental conditions and activity inside a laboratory. It uses different sensors to collect real-time data about temperature, human movement, and surrounding noise levels.

The system aims to help maintain a comfortable and organized laboratory environment by identifying conditions that may affect students' concentration, comfort, and laboratory activities.

**Project Objectives**

- Monitor the laboratory's temperature and humidity.
- Detect movement and periods of inactivity inside the laboratory.
- Monitor surrounding noise levels and identify excessive noise.
- Collect and display real-time sensor readings.
- Provide useful information about the overall condition of the laboratory.

**System Components and Nodes**

 ### Node 1 – Thermal Environment Monitor -Reuyan

**Sensor:** DHT22 Temperature and Humidity Sensor

**Data Collected:**
- Room temperature (°C)
- Relative humidity (%RH)
- Environmental condition classification

**Purpose:**

To monitor the temperature and humidity inside the laboratory and identify conditions that may affect student comfort and the operation of laboratory equipment.

**Conditions Monitored:**
- Excessively high room temperature
- Uncomfortable room conditions
- Temperature fluctuations
- Changes in humidity

### Node 2 – Laboratory Activity Detector - Enad

**Sensor:** HC-SR501 PIR Motion Sensor

**Data Collected:**
- Motion detection status
- Activity timestamps
- Periods with detected or undetected movement

**Purpose:**

To detect movement inside the laboratory and monitor activity during scheduled laboratory sessions.

**Conditions Monitored:**
- Movement inside the laboratory
- Extended periods without detected movement
- Unexpected activity during scheduled inactive periods
- Possible laboratory inactivity

### Node 3 – Acoustic Environment Monitor- Redelosa

**Sensor:** MAX4466 Microphone Amplifier Sound Sensor

**Data Collected:**
- Relative sound readings
- Noise classification (Quiet, Moderate, or Noisy)
- Changes in surrounding sound levels

**Purpose:**

To monitor noise conditions inside the laboratory and identify periods when excessive noise may affect students' concentration and laboratory activities.

**Conditions Monitored:**
- Excessive noise
- Loud conversations and disturbances
- Sudden increases in surrounding noise
- Periods of low or high sound activity

## Main Monitoring Parameters

| Parameter | Sensor | Main Function |
|---|---|---|
| Temperature and Humidity | DHT22 | Monitors indoor environmental conditions |
| Movement and Activity | HC-SR501 PIR | Detects movement and inactivity |
| Noise Level | MAX4466 | Monitors surrounding sound conditions |

## Expected System Output

The system is expected to provide:
- Real-time temperature and humidity readings.
- Laboratory movement and activity status.
- Sound readings with noise classifications.
- Notifications or warnings when monitored conditions reach defined thresholds.

## Overall Objective

To design and develop an IoT-based Smart Laboratory Monitoring System capable of collecting and displaying real-time information about the laboratory's thermal environment, physical activity, and acoustic conditions. The system aims to help identify environmental and activity-related conditions that may affect student comfort, concentration, and laboratory operations.

## Sensor Limitations

- **DHT22:** Measures ambient temperature and humidity but does not directly measure equipment temperature.
- **HC-SR501 PIR:** Detects movement but cannot determine the exact number or identity of people inside the laboratory.
- **MAX4466:** Provides relative sound readings and requires calibration for accurate decibel measurements. It cannot identify the source of the noise.

## Project Scope

This project focuses on monitoring three main laboratory conditions: temperature and humidity, movement, and noise levels. It does not identify individual students, count people accurately, or determine the exact source of sounds.
