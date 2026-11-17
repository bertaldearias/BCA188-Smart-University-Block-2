# Smart CCS — System Testing Documentation

**Course:** BCA188  
**Project:** Smart University System — Smart CCS  
**Block:** 2/B186.1

---

## 1. Overview

This document records the testing procedures, expected results, actual results, and identified issues during the development of the Smart CCS IoT Monitoring System.

Testing covers the ESP32 sensor nodes, MQTT communication, centralized dashboard, and system reliability.

## 2. Test Records

| Test ID | Component | Test Procedure | Expected Result | Actual Result | Status |
|---|---|---|---|---|---|
| T-001 | ESP32 Sensor Node | Connect an ESP32 to Wi-Fi | ESP32 connects successfully | Not yet tested | Pending |
| T-002 | MQTT Communication | Publish a test sensor reading | Broker receives the message | Not yet tested | Pending |
| T-003 | Dashboard | Publish a reading to an authorized topic | Dashboard displays the correct value | Not yet tested | Pending |
| T-004 | Connection Status | Disconnect a connected ESP32 | Dashboard eventually shows the node as offline | Not yet tested | Pending |
| T-005 | Reconnection | Restore Wi-Fi after disconnection | ESP32 reconnects and resumes publishing | Not yet tested | Pending |
| T-006 | Sensor Readings | Test sensor readings under changing conditions | Valid readings update correctly | Not yet tested | Pending |
| T-007 | Invalid Sensor Data | Simulate an invalid sensor reading | Invalid reading is not published as valid data | Not yet tested | Pending |

## 3. Group Testing Progress

| Group | Subsystem | Testing Status |
|---|---|---|
| 1 | Smart Laboratory Monitoring | Pending |
| 2 | Smart Classroom | Pending |
| 3 | Smart CCS Facilities | Pending |
| 4 | Smart Student Study Area | Pending |
| 5 | Smart Restroom | Pending |
| 6 | Smart Campus Weather Monitoring | Pending |

## 4. Bugs and Fixes

| Bug ID | Component | Issue Description | Fix Applied | Status |
|---|---|---|---|---|
| — | — | No issues documented yet | — | Pending |

## 5. Testing Notes

- Record actual results only after performing the corresponding tests.
- Update each test status to Pass or Fail based on observed results.
- Document errors and corrective actions.
- Attach relevant evidence when available.
- Retest components after applying fixes.

## 6. Final Testing Summary

**Status:** Pending Full System Integration and Testing

Final testing results will be documented before project submission.
