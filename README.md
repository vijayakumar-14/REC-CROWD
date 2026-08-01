# REC Crowd Monitor

**An IoT-Based Real-Time Crowd Monitoring & Management System for College Open Spaces**

Submitted for DEVS Club — IoT Task Evaluation, Rajalakshmi Engineering College

Author: **Vijaya Kumar A** — Mechatronics Engineering Department

---

## 📌 Overview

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

## 🎥 Circuit Simulation (Wokwi)

Two working circuit simulations of the sensing logic were built and tested on **Wokwi**, covering the two sensing scenarios used across the three locations.

### 1️⃣ Simulation for Dual Entry — REC Cafe (Ultrasonic Sensing)

Demonstrates the ultrasonic entry/exit logic used at REC Cafe's single doorway: two HC-SR04 sensors detect direction of movement, updating the occupancy count on the ESP32 and pushing the change to Firebase in real time.

https://github.com/user-attachments/assets/0d3d8c75-b4d2-4361-848e-670f381ead5b

### 2️⃣ Simulation for Multiple Entry — Hut Cafe & REC Mart (AI Camera Sensing)

Demonstrates why simple entry/exit counting breaks down in an open, multi-access space with several people entering/leaving from different points at once — and how the ESP32-CAM + on-device AI person-detection approach counts occupancy directly instead, avoiding that ambiguity.

https://github.com/user-attachments/assets/eb9d4b09-4a32-42e7-ad47-0d3260553787

---

## 🧩 The Problem

Students face unpredictable overcrowding at popular campus spots with **no advance warning** — they only find out a spot is packed after walking there, wasting their limited break time, while equally good alternatives sit empty nearby.

---

## 💡 The Solution

An IoT sensor network at each location detects real-time occupancy, classifies it as **Low / Moderate / High**, and pushes the live status to the REC Crowd Monitor app — before students even leave their seats.

**Sense → Stream → Classify → Display**

---

## 🏗️ System Architecture (3-Tier)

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

## 🔧 Hardware & Software Stack

**Hardware:** HC-SR04 ultrasonic sensor, ESP32 microcontroller, ESP32-CAM modules, 5V power supply with battery backup, weatherproof enclosures.

**Software:** Arduino IDE / C++ (firmware), MQTT + HTTP REST API (communication), Firebase Realtime Database (cloud), Google AI Studio + Android Studio (app), Firebase Cloud Messaging + Analytics (notifications & dashboards).

Reference firmware for both sensing node types is in the [`firmware/`](firmware) folder.

---

## 📊 Expected Performance

| Metric | Target |
|---|---|
| Crowd detection accuracy (AI camera) | ~90-95% |
| Entry/exit count accuracy (ultrasonic) | ~92-97% |
| Sensor-to-cloud latency | < 1 second |
| End-to-end update latency | 2-5 seconds |
| App auto-refresh interval | 15-20 seconds |

---

## 💰 Feasibility

- **Estimated pilot cost:** approx. ₹4,550 - ₹5,000 for all 3 locations
- **Cloud hosting:** ₹0 (Firebase free tier)
- **Scalable:** modular design extends to more locations without core architecture changes

---

## 📈 Measurable Impact (Projected)

- Up to ~40% reduction in average waiting/search time at canteens
- Reduced unnecessary walking to overcrowded spots
- More even space utilization across all three locations
- Data-backed peak-hour insights for campus administration

---

## 📁 Repository Contents

```
REC-CROWD/
├── README.md
├── REC_Crowd_Monitor_Presentation.pdf
├── REC_Crowd_Monitor_Technical_Report.pdf
├── Cost of Estimations and Bill of Materials.xlsx
├── Simulations/
│   ├── Simulation for Dual Entry.mp4          # REC Cafe — ultrasonic entry/exit sensing
│   └── Simulation for Multiple Entry.mp4      # Hut Cafe & REC Mart — AI camera occupancy sensing
├── source/                                    # Editable original files (pptx/docx)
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

## 🚀 Future Scope

- Campus Wi-Fi footfall analytics integration for higher accuracy
- AI-based crowd prediction (forecasting peak times from historical data)
- Expansion to library seats, parking lots, and free rooms
- Push notifications for "best time to visit" recommendations

---

## 🔗 Related Repository

- **Application source code:** [REC-CROWD-APPLICATION](https://github.com/vijayakumar-14/REC-CROWD-APPLICATION)

---

## 📄 License

This project was developed for academic submission (DEVS Club IoT Task Evaluation, Rajalakshmi Engineering College).

---

**Designed and Created by Vijaya Kumar A**
