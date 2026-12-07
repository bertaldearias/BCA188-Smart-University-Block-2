# Smart Laboratory Monitoring System

## Project Overview

The **Smart Laboratory Monitoring System** is an IoT-based project
designed to monitor fire-related hazards and environmental conditions
inside a computer laboratory. It uses sensors to collect real-time data
about smoke, combustible gases, temperature, and humidity.

The system aims to improve laboratory safety by detecting potential fire
hazards and identifying environmental conditions that may affect
students, laboratory equipment, and computer operations.

## Project Objectives

-   Detect smoke and combustible gases that may indicate potential fire
    hazards.
-   Monitor the laboratory's ambient temperature and humidity.
-   Identify abnormal environmental conditions through predefined
    thresholds.
-   Collect and display real-time sensor readings.
-   Provide audible and visual warnings when potentially hazardous
    conditions are detected.
-   Help improve laboratory safety through continuous environmental
    monitoring.

## System Components and Nodes

### Node 01 -- Fire and Smoke Detection Monitor

**Sensor:** MQ-2 Smoke and Combustible Gas Sensor

**Data Collected:** - Analog gas sensor readings - Smoke and combustible
gas detection levels - Fire-related hazard classification - Changes in
detected gas concentrations

**Purpose:**

To monitor the presence of smoke and combustible gases inside the
computer laboratory and identify readings that may indicate potential
fire-related hazards.

**Conditions Monitored:** - Increased smoke levels - Presence of
combustible gases - Sudden increases in sensor readings - Readings
exceeding predefined safety thresholds

### Node 02 -- Thermal Environment Monitor

**Sensor:** DHT22 Temperature and Humidity Sensor

**Data Collected:** - Room temperature (°C) - Relative humidity (%RH) -
Environmental condition classification - Temperature and humidity
fluctuations

**Purpose:**

To monitor the laboratory's ambient temperature and humidity and
identify environmental conditions that may affect student comfort and
the operation of computer equipment.

**Conditions Monitored:** - Excessively high room temperature -
Uncomfortable room conditions - Temperature fluctuations - Low or high
humidity levels

## Main Monitoring Parameters

  -----------------------------------------------------------------------
  Parameter               Sensor                  Main Function
  ----------------------- ----------------------- -----------------------
  Smoke and Combustible   MQ-2                    Detects smoke and
  Gases                                           combustible gas
                                                  concentrations

  Temperature             DHT22                   Monitors ambient
                                                  laboratory temperature

  Relative Humidity       DHT22                   Monitors indoor
                                                  humidity conditions
  -----------------------------------------------------------------------

## Expected System Output

The system is expected to provide: - Real-time smoke and combustible gas
sensor readings. - Fire-related hazard status based on configured
thresholds. - Real-time laboratory temperature and humidity readings. -
Environmental condition classifications. - Audible warnings through a
buzzer when hazardous readings are detected. - Visual warning indicators
through LEDs. - Notifications or alerts when monitored conditions exceed
defined thresholds.

## Overall Objective

To design and develop an IoT-based Smart Laboratory Monitoring System
capable of detecting potential fire-related hazards and monitoring the
thermal environment of a computer laboratory. The system aims to improve
laboratory safety by providing real-time information about smoke,
combustible gases, temperature, and humidity, allowing administrators to
identify potentially hazardous conditions and respond accordingly.

## Sensor Limitations

-   **MQ-2:** Detects smoke and various combustible gases but cannot
    independently confirm the presence of fire. Its readings are
    affected by gas type, sensor calibration, temperature, and humidity.
    It is not a certified fire alarm detector.
-   **DHT22:** Measures ambient temperature and relative humidity but
    does not directly measure the temperature of individual computers or
    electronic components.
-   **MQ-2:** Provides analog sensor readings that require calibration
    and appropriate threshold configuration. It cannot identify the
    exact type or source of detected gas.

## Project Scope

This project focuses on two main monitoring areas: fire-related hazard
detection and thermal environmental monitoring. It uses the MQ-2 sensor
to detect smoke and combustible gases and the DHT22 sensor to monitor
laboratory temperature and humidity.

The system does not identify the exact source of smoke or gas,
independently confirm an actual fire, detect equipment-level
overheating, or measure other air-quality parameters such as carbon
dioxide and particulate matter. It serves as an IoT-based supplementary
laboratory monitoring and warning system and is not a replacement for
certified fire detection and protection equipment.

## MQTT Setup

The firmware publishes sensor readings and alert states as JSON over
MQTT. To configure Wi-Fi, copy
`include/mqtt_config.example.h` to `include/mqtt_config.local.h` and set
`WIFI_SSID` and `WIFI_PASSWORD`. The local file is ignored by Git so
network credentials are not committed.

The default broker is the public Mosquitto test broker at
`test.mosquitto.org:1883`. It is unauthenticated and unencrypted; use it
only for testing and do not publish sensitive data. Change
`MQTT_BROKER_URI` in the local config to use another broker. Telemetry is
published every two seconds to
`smart-lab/<device-mac>/telemetry` (with the configured topic prefix),
and can be inspected with an MQTT subscriber on that topic.
