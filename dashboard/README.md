# Smart CCS — Centralized Monitoring Dashboard

## Overview

The Smart CCS Dashboard is the centralized monitoring interface for the BCA188 Block 2 Smart University System project.

It will display real-time sensor readings and connection statuses from 18 ESP32 nodes across six proposed subsystems.

## Supported Subsystems

1. Smart Laboratory Monitoring System
2. Smart Classroom
3. Smart CCS Facilities
4. Smart Student Study Area
5. Smart Restroom
6. Smart Campus Weather Monitoring System

## Planned Features

- Real-time sensor readings from ESP32 nodes
- Online and offline status for each node
- Organized monitoring sections for all six subsystems
- MQTT communication using authorized Block 2 topics
- Clear display of measurements and their units
- Optional charts and notifications

## System Communication

ESP32 nodes publish sensor data to the instructor-managed MQTT broker.

The dashboard will receive authorized Block 2 data through the broker's WebSocket interface.

## Development Status

**Status:** Planned — Pending Development and Integration

The dashboard implementation and setup instructions will be added as development progresses.
