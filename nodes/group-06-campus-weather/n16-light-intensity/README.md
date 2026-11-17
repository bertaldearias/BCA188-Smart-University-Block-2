# Node 16 — Outdoor Light Intensity Monitor

**Owner:** Arias  
**Subsystem:** Group 6 — Smart Campus Weather Monitoring System  
**Node ID:** n16  
**Sensor:** BH1750 Light Intensity Sensor  
**Microcontroller:** ESP32  
**Development Environment:** Arduino IDE

## Purpose

To measure outdoor ambient light intensity and monitor changes in brightness throughout the day within the selected CCS outdoor monitoring area.

## Data Collected

| Parameter | Unit |
|---|---|
| Outdoor Light Intensity | lux |

## Planned Functionality

- Read ambient light intensity using the BH1750 sensor.
- Connect to the authorized Block 2 MQTT broker.
- Publish sensor readings using the approved MQTT topic format.
- Report the node's online and offline status.
- Reconnect automatically after temporary connection failures.
- Display sensor readings on the centralized Smart CCS dashboard.

## Files

The following files will be added during firmware development:

- `n16-light-intensity.ino` — Arduino firmware
- `secrets.example.h` — Configuration template without actual passwords

## Development Status

**Status:** Proposed — Pending Firmware Development and Testing
