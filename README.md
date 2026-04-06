# 🚀 Arduino SumoBot – Complete Competition Guide

**Autonomous Sumo Robot** – Aggressive attack, smart line avoidance, and efficient patrol. **Competition ready!** 🥇🤖

---

## 📋 Table of Contents
- [Features](#features)
- [Parts List](#parts-list)
- [Wiring Overview](#wiring-overview)
- [Pin Connections](#pin-connections)
- [Software Setup](#software-setup)
- [Behavior Modes](#behavior-modes)
- [Configurable Parameters](#configurable-parameters)
- [Competition Tuning](#competition-tuning)
- [Serial Monitor](#serial-monitor)
- [Troubleshooting](#troubleshooting)
- [License](#license)

---

## 🎯 Features

- **Front Attack** – Push enemies with full PWM if they are <60 cm.  
- **Line Avoidance** – Front IR: spin; Back IR: move forward.  
- **Side Detection** – Pivot left/right to track side enemies.  
- **Caterpillar Patrol** – Optimized 0.5 s cycles for arena coverage.  
- **5 s Startup Delay** – Ensures safe competition start.  
- **Real-Time Debug** – Serial monitor reports all sensors and actions.  

---

## 🛒 Parts List

**Core Components**
- Arduino Uno R3
- L298N Motor Driver
- Grove Ultrasonic Sensor
- HC-SR04 Ultrasonic Sensor ×2

**Sensors**
- TCRT5000 IR Sensors ×3

**Motors & Drive**
- 6V–12V Geared DC Motors ×2
- Robot Wheels (60–80 mm) ×2

**Power & Chassis**
- 7.4V 2S LiPo Battery
- Acrylic Chassis Kit
- Jumper Wires

---

## 🔌 Wiring Overview

- **IR Sensors**
  - Front Left → Arduino A0
  - Front Right → Arduino A1
  - Back → Arduino A2
- **Ultrasonic Sensors**
  - Grove Front → Arduino Pin 4
  - HC-SR04 Left → Trig: 2, Echo: 3
  - HC-SR04 Right → Trig: 7, Echo: 8
- **Motors via L298N**
  - Left Motor → IN3/IN4: M2A(6)/M2B(5)
  - Right Motor → IN1/IN2: M1A(10)/M1B(9)
  - Motor power → 7.4 V battery to L298N (+Red, GND Black)
- **Arduino Power**
  - USB for programming
  - LiPo for autonomous run

---

## 📡 Pin Connections

| Component | Arduino Pin | Notes |
|-----------|-------------|-------|
| IR Front Left | A0 | Detect white line |
| IR Front Right | A1 | Detect white line |
| IR Back | A2 | Detect white line |
| Ultrasonic Front | 4 | Grove library handles trigger/echo |
| Left HC-SR04 | Trig: 2, Echo: 3 | Side enemy detection |
| Right HC-SR04 | Trig: 7, Echo: 8 | Side enemy detection |
| Right Motor | M1A: 10, M1B: 9 | Controlled via L298N |
| Left Motor | M2A: 6, M2B: 5 | Controlled via L298N |

---

## 💻 Software Setup

### 1️⃣ Install Libraries
- Open Arduino IDE → Tools → Manage Libraries → Install:
  - `Ultrasonic` by Ivankuznetsov

### 2️⃣ Upload Code
1. Open `SumoBot.ino`  
2. Tools → Board → Arduino Uno  
3. Tools → Port → COMx  
4. Sketch → Upload  
5. Open Serial Monitor → 9600 baud

### 3️⃣ Power Sequence
1. Upload via USB  
2. Disconnect USB  
3. Connect 7.4 V LiPo battery to L298N  
4. Observe 5 s startup delay in Serial Monitor

---

## 🧠 AI Behavior Engine

**Priority Decision Tree:**

1. **Front IR detects white line** → TURN AROUND, stop attack  
2. **Back IR detects white line** → MOVE FORWARD, stop attack  
3. **Front enemy < ENEMY_DISTANCE** → PUSH ATTACK forward  
4. **Left enemy < ENEMY_DISTANCE** → PIVOT LEFT  
5. **Right enemy < ENEMY_DISTANCE** → PIVOT RIGHT  
6. **Otherwise** → Caterpillar Patrol pattern  

---

## ⚙️ Configurable Parameters

```cpp
#define WHITE_LINE_THRESHOLD 700     // IR calibration
#define ENEMY_DISTANCE 80            // Attack range in cm
#define ATTACK_SPEED 220             // Full forward PWM
#define PATROL_SPEED 100             // Patrol speed
#define TURN_SPEED 130               // Pivot speed
#define BACK_FORWARD_SPEED 90        // Move forward for back IR recovery
#define RECOVERY_DURATION 250        // ms for line recovery
