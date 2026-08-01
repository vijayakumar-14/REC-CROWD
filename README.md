



# REC Crowd Monitor

**An IoT-Based Real-Time Crowd Monitoring & Management System for College Open Spaces**

Submitted for DEVS Club — IoT Task Evaluation, Rajalakshmi Engineering College

Author: **Vijaya Kumar A** — Mechatronics Engineering Department

---

## Overview

REC Crowd Monitor helps students, faculty, and visitors at REC check the **live crowd status** of three high-footfall open campus spaces — **REC Cafe, Hut Cafe, and REC Mart** — before walking there, so they can pick the least crowded spot and spend less time waiting and more time on their break.

The system uses a **hybrid IoT sensing approach**, a cloud pipeline, and a native Android app to turn campus open spaces into "smart spaces."

<p align="center">
  <img src="screenshots/live_status.png" alt="Live Status Screen" width="260"/>
  &nbsp;&nbsp;
  <img src="screenshots/support_tab.png" alt="Support Tab" width="260"/>
</p>

<p align="center">
  <em>Left: Live Status tab showing real-time crowd levels at REC Cafe, Hut Cafe, and REC Mart. Right: Support tab.</em>
</p>

<p align="center">
  <em>Note: The crowd data shown above is simulated/mock data for demonstration purposes. Live data will be reflected once the physical sensors are installed and deployed at each location.</em>
</p>

Application source code: [REC-CROWD-APPLICATION](https://github.com/vijayakumar-14/REC-CROWD-APPLICATION)

---

## Circuit Simulation (Wokwi)

A working circuit simulation of the sensing logic was built and tested on **Wokwi**.

Watch the simulation: [simulation.mp4](simulation.mp4)

<!--
  To make this play as an inline video directly in the README (instead of just
  a download link), do the following on GitHub.com:
  1. Open this README.md file in the GitHub web editor (click the pencil / Edit icon).
  2. Click into the body wherever you want the video to appear (e.g. right below
     this section heading).
  3. Drag and drop simulation.mp4 from your computer directly into the text box.
  GitHub will automatically upload it to its media CDN and insert a special
  video embed tag -- this is the only way GitHub renders an inline, playable
  video preview in a README. A plain link or relative path (like the one above)
  will only ever show as a clickable download link, not an inline player.
  Once you do this, you can remove the plain link above if you'd like, or keep
  both as a fallback.
-->
https://github.com/user-attachments/assets/64f137de-ea43-437c-a736-954bf0fb09e9

---

## The Problem

Students face unpredictable overcrowding at popular campus spots with **no advance warning** — they only find out a spot is packed after walking there, wasting their limited break time, while equally good alternatives sit empty nearby.

---

## The Solution

An IoT sensor network at each location detects real-time occupancy, classifies it as **Low / Moderate / High**, and pushes the live status to the REC Crowd Monitor app — before students even leave their seats.

**Sense → Stream → Classify → Display**

---

## System Architecture (3-Tier)

| Tier | Layer | Description |
|---|---|---|
| 1 | Sensing Layer | Hybrid sensing per location (see below) |
| 2 | Cloud Layer | Wi-Fi (MQTT/HTTP) → Firebase Realtime Database → threshold classification |
| 3 | Application Layer | REC Crowd Monitor app (student live-status view) + Admin Dashboard (analytics) |

### Hybrid Sensing Approach

A single entry/exit counting method doesn't work reliably everywhere — open, multi-access spaces cause counting drift. So sensing is chosen per location type:

| Location | Type | Sensing Method |
|---|---|---|
| **REC Cafe** | Single-doorway | Ultrasonic entry/exit counting (HC-SR04 + ESP32) |
| **Hut Cafe** | Open, multi-access | AI-based direct occupancy counting (ESP32-CAM + on-device person-detection model) |
| **REC Mart** | Open, multi-access | AI-based direct occupancy counting (ESP32-CAM + on-device person-detection model) |

See the Technical Report (Section 4.4) for the full rationale.

---

## Hardware & Software Stack

**Hardware:** HC-SR04 ultrasonic sensor, ESP32 microcontroller, ESP32-CAM modules, 5V power supply with battery backup, weatherproof enclosures.

**Software:** Arduino IDE / C++ (firmware), MQTT + HTTP REST API (communication), Firebase Realtime Database (cloud), Google AI Studio + Android Studio (app), Firebase Cloud Messaging + Analytics (notifications & dashboards).

Reference firmware for both sensing node types is in the [`firmware/`](firmware) folder.

---

## Expected Performance

| Metric | Target |
|---|---|
| Crowd detection accuracy (AI camera) | ~90-95% |
| Entry/exit count accuracy (ultrasonic) | ~92-97% |
| Sensor-to-cloud latency | < 1 second |
| End-to-end update latency | 2-5 seconds |
| App auto-refresh interval | 15-20 seconds |

---

## Feasibility

- **Estimated pilot cost:** approx. ₹4,550 - ₹5,000 for all 3 locations
- **Cloud hosting:** ₹0 (Firebase free tier)
- **Scalable:** modular design extends to more locations without core architecture changes

---

## Measurable Impact (Projected)

- Up to ~40% reduction in average waiting/search time at canteens
- Reduced unnecessary walking to overcrowded spots
- More even space utilization across all three locations
- Data-backed peak-hour insights for campus administration

---

## Repository Contents

```
REC-CROWD/
├── README.md
├── REC_Crowd_Monitor_Presentation.pdf
├── REC_Crowd_Monitor_Technical_Report.pdf
├── Cost of Estimations and Bill of Materials.xlsx
├── simulation.mp4                          # Wokwi circuit simulation recording
├── source/                                 # Editable original files (pptx/docx)
├── diagrams/
│   ├── REC_Crowd_Monitor_System_Architecture_Diagram.pdf
│   ├── REC_Crowd_Monitor_Block_Diagram.pdf
│   └── REC_Crowd_Monitor_Flowchart.pdf
├── firmware/
│   ├── REC_Cafe_Ultrasonic_Node.ino
│   └── HutCafe_RECMart_AICamera_Node.ino
└── screenshots/
    ├── live_status.png
    └── support_tab.png
```

---

## Future Scope

- Campus Wi-Fi footfall analytics integration for higher accuracy
- AI-based crowd prediction (forecasting peak times from historical data)
- Expansion to library seats, parking lots, and lab occupancy
- Push notifications for "best time to visit" recommendations

---

## Related Repository

- **Application source code:** [REC-CROWD-APPLICATION](https://github.com/vijayakumar-14/REC-CROWD-APPLICATION)

---

## License

This project was developed for academic submission (DEVS Club IoT Task Evaluation, Rajalakshmi Engineering College).

---

**Designed and Created by Vijaya Kumar A**
