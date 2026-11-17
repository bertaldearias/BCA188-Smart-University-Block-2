
# Smart CCS — Data Registry

**Course:** BCA188
**Block:** 2
**Project:** Smart University System — Smart CCS

## Proposed Data Registry

| Node | Owner | Sensor | Quantity | Subject / Location | Purpose | MQTT Topic | Unit | Interval |
|---|---|---|---|---|---|---|---|---|
| n01 | Reuyan | DHT22 | Air Temperature | CCS Embedded Laboratory | Monitor laboratory temperature | TBD | °C | On change or 60 s |
| n01 | Reuyan | DHT22 | Relative Humidity | CCS Embedded Laboratory | Monitor laboratory humidity | TBD | %RH | On change or 60 s |
| n02 | Enad | HC-SR501 PIR | Motion Detection Status | CCS Embedded Laboratory | Detect movement and possible inactivity | TBD | Binary | On change or 60 s |
| n03 | Redelosa | MAX4466 | Relative Sound Level | CCS Embedded Laboratory | Monitor ambient noise conditions | TBD | Relative level | On change or 60 s |
| n10 | Gallarde | MAX4466 | Relative Sound Level | CCS 4th Floor Left Wing Open Study Area | Monitor noise levels | TBD | Relative level | On change or 60 s |
| n11 | Martin | HC-SR04 and HC-SR501 | Seat Occupancy Status | CCS 4th Floor Left Wing Open Study Area - Seat A (Proposed) | Monitor seat availability | TBD | Binary | On change or 60 s |
| n11 | Martin | HC-SR501 | Motion Detection Status | CCS 4th Floor Left Wing Open Study Area - Seat A (Proposed) | Detect nearby movement | TBD | Binary | On change or 60 s |
| n12 | Cobrado | DHT22 | Air Temperature | CCS 4th Floor Left Wing Open Study Area | Monitor ambient temperature | TBD | °C | On change or 60 s |
| n12 | Cobrado | DHT22 | Relative Humidity | CCS 4th Floor Left Wing Open Study Area | Monitor ambient humidity | TBD | %RH | On change or 60 s |
| n16 | Arias | BH1750 | Light Intensity | CCS Outdoor Area A (Proposed) | Monitor outdoor brightness | TBD | lux | On change or 60 s |
| n17 | William | YL-83 | Wet/Dry Status | CCS Outdoor Rain Station A (Proposed) | Detect possible rainfall | TBD | Binary | On change or 60 s |
| n18 | Nashema | SHT31 | Air Temperature | CCS Outdoor Area A (Proposed) | Monitor outdoor temperature | TBD | °C | On change or 60 s |
| n18 | Nashema | SHT31 | Relative Humidity | CCS Outdoor Area A (Proposed) | Monitor outdoor humidity | TBD | %RH | On change or 60 s |

## Pending Subsystems

The following groups have not yet submitted finalized sensor data for the registry:

- Group 2 — Smart Classroom (n04–n06)
- Group 3 — Smart CCS Facilities (n07–n09)
- Group 5 — Smart Restroom (n13–n15)

## Notes

- Each row represents one proposed measurement or data point.
- A single ESP32 node may have multiple registry entries.
- Data uniqueness is based on the measured quantity and exact subject or location.
- Exact outdoor monitoring locations and seat designations are pending confirmation.
- MQTT topics will be updated after the instructor provides the approved topic structure.
- Measurement intervals are proposed and subject to final implementation.
- Sensor data and locations must be checked for uniqueness with Block 1 before the registry freeze on November 24, 2026.
- Final entries are subject to instructor approval.

## Registry Status

**Status:** Draft — Pending Completion and Approval
