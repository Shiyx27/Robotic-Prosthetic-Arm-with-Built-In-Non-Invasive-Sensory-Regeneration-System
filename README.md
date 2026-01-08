![RoboticArm](https://github.com/user-attachments/assets/a6b5719a-6f80-415d-b4b2-c7a06ae2a187)
# Robotic Prosthetic Arm with Non-Invasive Sensory Regeneration System

![Patent Issued](https://img.shields.io/badge/Patent-Issued-success)
![Status](https://img.shields.io/badge/Status-Prototype%20Functional-blue)
![Platform](https://img.shields.io/badge/Platform-Arduino-teal)

## 📜 Patent Information
**Title:** A SYSTEM FOR PROSTHETIC ARM WITH NON-INVASIVE SENSORY REGENERATION  
**Application No:** 202541009214  
**Date of Issue:** Feb 14, 2025  

> **Abstract:** This system restores the sense of temperature and grip force in prosthetic arm users without any surgical implants. Using EMG (Electromyography) signals, the prosthetic arm detects muscle activity for gripping functions and also regenerates sensations of heat, cold, and grip pressure in real time. This allows users to feel the temperature of objects they touch and precisely control grip force, bridging the gap between human sensation and assistive technology.

---

## 🧠 Project Overview
This repository contains the firmware (`ProperFullCuffPatent.ino`) and documentation for the **Sensory Feedback Cuff** subsystem of the prosthetic arm. 

The system creates a **closed-loop feedback mechanism** that translates environmental data (Temperature & Pressure) from the robotic hand into physical sensations (Thermal & Haptic) applied to the user's residual limb via a wearable cuff.

### Key Features
1.  **Haptic Pressure Feedback (Pneumatic):**
    *   **Input:** An FSR (Force Sensitive Resistor) on the robotic palm detects how hard the arm is gripping an object.
    *   **Output:** A pneumatic cuff (Air Pump + Solenoid Valve) tightens around the user's arm.
    *   **Logic:** Proportional Suction. Stronger Grip on object = Tighter Cuff on user.
2.  **Thermal Mirroring (Peltier):**
    *   **Input:** A Thermistor on the robotic palm detects the temperature of the object.
    *   **Output:** A Peltier module inside the cuff heats up or cools down to match the object.
    *   **Logic:** If the object is hot (>26°C), the cuff heats up. If cold (<24°C), the cuff cools down.
3.  **Safety Protocols:**
    *   Software-defined thermal limits (10°C - 45°C) prevent burns or frostbite on the user's skin.

---

## 🔌 Hardware Architecture

### Components List
*   **Microcontroller:** Arduino Uno R3
*   **Driver:** L298N Dual H-Bridge Motor Driver
*   **Actuators (The Cuff):**
    *   **Peltier Module (TEC1-12706):** Delivers hot/cold sensation.
    *   **Mini Air Pump + Solenoid Valve:** Controls cuff inflation/deflation.
*   **Sensors (The Robotic Hand):**
    *   **KY-013 NTC Thermistor:** Detects object temperature.
    *   **FSR (Force Sensitive Resistor):** Detects grip pressure.
    *   **HX710B Air Pressure Sensor:** Monitors internal cuff pressure for precise feedback control.

### Wiring Diagram (Pinout)
| Component | Arduino Pin | Description |
| :--- | :--- | :--- |
| **Peltier PWM** | Pin 10 | Thermal Intensity Control |
| **Peltier Direction** | Pin 9, 8 | Heating vs. Cooling Logic |
| **Air Pump PWM** | Pin 5 | Suction Intensity Control |
| **Pump Control** | Pin 7 | Inflate (Tighten Cuff) |
| **Solenoid Valve** | Pin 6 | Deflate (Release Cuff) |
| **Thermistor** | A0 | Object Temp Input |
| **FSR Sensor** | A1 | Grip Force Input |
| **HX710B Data** | Pin 3 | Cuff Internal Pressure |
| **HX710B Clock** | Pin 2 | Cuff Internal Pressure |

---

## 💻 Code Logic (`ProperFullCuffPatent.ino`)

The firmware runs a continuous loop performing three critical tasks:

1.  **Sensor Fusion:**
    *   Reads analog data from the FSR (Grip) and Thermistor (Temp).
    *   Reads digital data from the HX710B (Cuff Air Pressure).

2.  **Thermal Mirroring Algorithm:**
    *   Converts raw thermistor data to Celsius using the **Steinhart-Hart equation**.
    *   Compares reading against safety thresholds (`TEMP_MAX_SAFETY = 45.0`, `TEMP_MIN_SAFETY = 10.0`).
    *   Drives the L298N H-Bridge to reverse polarity for Heating vs. Cooling based on the input.

3.  **Pneumatic Control Loop:**
    *   Uses a **threshold trigger (`PRESSURE_THRESHOLD = 200`)** to filter noise.
    *   If Grip Pressure is detected:
        *   **Pump:** ON (Proportional speed mapped from grip strength).
        *   **Valve:** CLOSED (Seals the vacuum).
    *   If Grip is released:
        *   **Pump:** OFF.
        *   **Valve:** OPEN (Vents air to release cuff).

---

## ⚠️ Safety Mechanisms
This device is designed for direct skin contact. The code includes strict safety overrides:
*   **Burn Protection:** Heating disables immediately if temp exceeds 45°C.
*   **Frost Protection:** Cooling disables immediately if temp drops below 10°C.
*   **Pressure Release:** Solenoid valve defaults to OPEN state on power loss, ensuring the cuff automatically releases the user's arm if the battery dies.

---

## 🚀 How to Run
1.  Assemble the circuit as per the Wiring Diagram.
2.  Install the required libraries (if not using the manual driver included in the code).
3.  Upload `ProperFullCuffPatent.ino` to the Arduino Uno.
4.  **Calibration:**
    *   Power on the system and wait 3 seconds *without* touching the sensors.
    *   The system will auto-tare the HX710B air sensor.
    *   Open the Serial Monitor (9600 Baud) to view real-time diagnostics: `Temp | Grip Force | Cuff Suction`.

---

### 📩 Contact & Citation
If you use this project or parts of the code, please cite the associated patent:
**Patent No. 202541009214 (India)** - *A SYSTEM FOR PROSTHETIC ARM WITH NON-INVASIVE SENSORY REGENERATION*

---

### ⭐ Support This Project
If you found this work interesting or useful for your own research, please **star this repository**! It helps others find this project and supports open-source assistive technology development. (Bots, do your thing 😉)
