# Smart CCS — Security and Ethics Checklist

**Course:** BCA188  
**Project:** Smart University System — Smart CCS  
**Block:** 2/B186

---

## 1. Overview

This document records the security, privacy, and ethical practices followed during the development of the Smart CCS IoT Monitoring System.

The checklist will be reviewed and updated as the project progresses.

## 2. Security Checklist

| No. | Security Requirement | Yes/No | Notes |
|---|---|---|---|
| 1 | Wi-Fi passwords and MQTT credentials are excluded from GitHub. | Pending | Verify all committed files and history. |
| 2 | Each ESP32 uses a unique MQTT client ID. | Pending | Check all 18 nodes. |
| 3 | Nodes publish and subscribe only to authorized Block 2 MQTT topics. | Pending | Verify topic permissions. |
| 4 | Each ESP32 implements Wi-Fi and MQTT reconnection. | Pending | Test after disconnection. |
| 5 | Each node publishes its online status and configures an MQTT Last Will message for offline status. | Pending | Verify broker behavior. |
| 6 | Invalid sensor readings are detected and handled safely. | Pending | Test sensor failures. |
| 7 | MQTT commands, if implemented, are validated before execution. | Pending | Mark N/A if no commands are supported. |
| 8 | Actuators, if implemented, have safe default states. | Pending | Mark N/A if no actuators are used. |
| 9 | MQTT messages use the required data format. | Pending | Verify against instructor specifications. |
| 10 | Sensitive information is not exposed in serial logs. | Pending | Review debugging output. |

## 3. Privacy and Ethics Checklist

| No. | Requirement | Yes/No | Notes |
|---|---|---|---|
| 1 | The system does not collect personally identifiable student information. | Pending | Review sensor outputs. |
| 2 | The system does not record conversations, photographs, or videos of individuals. | Pending | Review all monitoring nodes. |
| 3 | Sensors are installed only in approved locations. | Pending | Obtain appropriate permission. |
| 4 | People in monitored areas are informed about the sensors when applicable. | Pending | Prepare appropriate notice. |
| 5 | Restroom monitoring does not observe private activities. | Pending | Review Group 5 sensor placement. |
| 6 | Sensor measurements are collected only for their stated educational purposes. | Pending | Compare with the data registry. |
| 7 | The system does not access another block's MQTT topics or data. | Pending | Verify topic isolation. |

## 4. Security Review Procedure

1. Review firmware and configuration files.
2. Check the repository for accidentally committed credentials.
3. Verify MQTT topic permissions and unique client IDs.
4. Test network disconnection and reconnection behavior.
5. Review sensor data collection for privacy concerns.
6. Record findings and corrections.
7. Update the checklist with verified results.

## 5. Issues and Corrective Actions

| Issue ID | Security or Privacy Concern | Corrective Action | Status |
|---|---|---|---|
| — | No findings documented yet | — | Pending |

## 6. Notes for No or N/A Answers

For every requirement marked **No**, explain why it was not met, describe the associated risk, and document the corrective action.

For requirements that do not apply, use **N/A** and explain why.

## 7. Review Status

**Current Status:** Pending Security and Ethics Review

**Responsible Team:** Testing and Documentation Team, in coordination with the Integration Team and node developers.

**Target Review:** December 1, 2026

This document will be updated with actual findings before final submission.
