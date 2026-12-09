# Smart CCS — Centralized Monitoring Dashboard

---

## 1. Overview

The Smart CCS Dashboard is the centralized monitoring interface for the BCA188 Block 2 Smart University System project.

It will display real-time sensor readings and connection statuses from 4 ESP32 nodes across 4 proposed subsystems.

---

## 2. Supported Subsystems

1. Smart Laboratory
2. Smart Classroom
3. Smart Restroom
4. Smart Campus Weather

---

## 3. Planned Features

- Real-time sensor readings from ESP32 nodes
- Online and offline status for each node
- Organized monitoring sections for all six subsystems
- MQTT communication using authorized Block 2 topics
- Clear display of measurements and their units
- Optional charts and notifications

---

## 4. System Communication

ESP32 nodes publish sensor data to the instructor-managed MQTT broker.

The dashboard will receive authorized Block 2 data through the broker's WebSocket interface.

---

## 5. Development Status

**Status:** Planned — Pending Development and Integration

The dashboard implementation and setup instructions will be added as development progresses.
