# 🌧️ ESP32 Rain & Water Level Early Warning System (EWS)

**Rancang Bangun Alat Monitoring Air Hujan dan Ketinggian Muka Air Berbasis ESP32**

A real-time environmental monitoring and early warning system prototype built with an **ESP32 DevKit V1**, a **conductive rain sensor**, and an **HC-SR04 ultrasonic distance sensor**. Developed as a final project for the Internet of Things course at **Universitas Bina Sarana Informatika (2026)**[cite: 1, 2, 13].

---

## 📋 Table of Contents
- [Features](#-features)
- [System Architecture & Pinout](#-system-architecture--pinout)
- [Hardware Components (BOM)](#-hardware-components-bom)
- [Alert Threshold Logic](#-alert-threshold-logic)
- [Software Dependencies & Setup](#-software-dependencies--setup)
- [Testing & Validation](#-testing--validation)
- [Future Improvements](#-future-improvements)
- [Authors](#-authors)

---

## ✨ Features
* **Dual-Parameter Real-Time Monitoring:** Tracks rainfall intensity via 12-bit ADC (`0–4095`) and surface water distance via 40 kHz ultrasonic pulses[cite: 3, 10].
* **3-Tier Automated Alert Classification:** Categorizes conditions into **Aman (Safe)**, **Waspada (Warning)**, and **BAHAYA! (Danger)** using priority `OR` (`||`) logic[cite: 3, 24].
* **Multi-Modal Local Feedback:** Displays live sensor readings on a `128x64` I2C OLED alongside color-coded LEDs and pulsed/continuous active buzzer alarms[cite: 11, 21].
* **Hardware & Software Safeguards:** Includes a `1 kΩ / 2 kΩ` voltage divider on the HC-SR04 `ECHO` pin (`5V → 3.33V`) to protect the ESP32 GPIO, plus a `30,000 µs` timeout and `999 cm` fail-safe to prevent false flood alarms[cite: 18, 20, 24].

---

## 🔌 System Architecture & Pinout

| Component | Component Pin | ESP32 DevKit V1 Pin | Notes |
| :--- | :--- | :--- | :--- |
| **Rain Sensor** | `VCC` / `GND` | `3V3` / `GND` | 3.3V power supply |
| **Rain Sensor** | `A0` | `GPIO 34` | 12-bit Analog Input (`0–4095`) |
| **HC-SR04 Ultrasonic** | `VCC` / `GND` | `VIN (5V)` / `GND` | 5V power supply |
| **HC-SR04 Ultrasonic** | `TRIG` | `GPIO 5` | 10 µs ultrasonic trigger pulse |
| **HC-SR04 Ultrasonic** | `ECHO` | `GPIO 18` | Connected via **1 kΩ & 2 kΩ voltage divider** (`~3.33V`) |
| **OLED SSD1306 (0.96")** | `VCC` / `GND` | `3V3` / `GND` | 3.3V power supply |
| **OLED SSD1306 (0.96")** | `SDA` / `SCL` | `GPIO 21` / `GPIO 22` | I2C communication (Address: `0x3C`) |
| **Green LED** | Anode (`+`) | `GPIO 4` | Via `220 Ω` resistor (Status: *Aman*) |
| **Yellow LED** | Anode (`+`) | `GPIO 2` | Via `220 Ω` resistor (Status: *Waspada*) |
| **Red LED** | Anode (`+`) | `GPIO 15` | Via `220 Ω` resistor (Status: *BAHAYA!*) |
| **Active Buzzer** | Signal (`+`) | `GPIO 23` | Audio alarm output |[cite: 16]

*(Add `![Schematic](hardware/mokxi_schematic.png)` here)*

---

## 🛠️ Hardware Components (BOM)
* 1× ESP32 DevKit V1[cite: 13]
* 1× Breadboard (830 tie-points)[cite: 14]
* 1× Ultrasonic Sensor HC-SR04[cite: 14]
* 1× Rain Sensor Module (Nickel-plated conductive board + LM393 control board)[cite: 9, 14]
* 1× 0.96" OLED Display SSD1306 (I2C, 4-pin)[cite: 14]
* 1× Active Buzzer Module (3-pin)[cite: 14]
* 3× 5mm LEDs (Green, Yellow, Red)[cite: 14]
* 3× `220 Ω` Resistors (LED current limiting)[cite: 14]
* 1× `1 kΩ` & 1× `2 kΩ` Resistors (`ECHO` pin voltage divider)[cite: 14]
* Jumper Wires (M-M, F-M, F-F) & USB Data Cable[cite: 14, 15]

---

## 🚨 Alert Threshold Logic

Thresholds are calibrated for miniature watershed ("Daerah Aliran Sungai") demonstration testing[cite: 15, 20]:

| Status | Trigger Condition | Visual Indicator (LED) | Audio Indicator (Buzzer) |
| :--- | :--- | :--- | :--- |
| **Aman (Kering)** | `Rain >= 2500` AND `Distance >= 4 cm` | 🟢 Green ON (Steady) | OFF |
| **Waspada** | `1800 <= Rain < 2500` AND `Distance >= 4 cm` | 🟡 Yellow Blinking (`200 ms`) | Intermittent beep (`200 ms` on/off) |
| **BAHAYA!** | `Rain < 1800` **OR** `Distance < 4 cm` | 🔴 Red ON (Steady) | Continuous alarm |[cite: 20, 21, 34]

---

## 💻 Software Dependencies & Setup
1. Install **Arduino IDE** (with ESP32 board support) or open the circuit in **Mokxi**[cite: 13, 15].
2. Install the required libraries via Arduino Library Manager:
   * `Wire.h` (built-in)
   * `Adafruit GFX Library`
   * `Adafruit SSD1306`[cite: 12]
3. Open `firmware/Projek_final_Version_2/Projek_final_Version_2.ino`[cite: 29].
4. Select **DOIT ESP32 DEVKIT V1**, set Serial Monitor baud rate to **115200**, and upload[cite: 13, 15].

---

## 🧪 Testing & Validation
Functional tests verified all scenarios across both Mokxi simulation and physical water container trials[cite: 21]:
* **Dry / Normal:** `Rain: 4095` | `Distance: 99 cm` → **Aman (Kering)**[cite: 21]
* **Light Drizzle:** `Rain: 1800–2499` | `Distance: ≥ 4 cm` → **Waspada**[cite: 21]
* **Heavy Rain:** `Rain: < 1800` | `Distance: ≥ 4 cm` → **BAHAYA!**[cite: 21, 22]
* **Rising Water Level:** `Rain: 4095` | `Distance: < 4 cm` → **BAHAYA!**[cite: 22]
* **Ultrasonic Fail-Safe:** `Duration: 0 µs` (timeout) → defaults to `Distance: 999 cm` without triggering false flood alarms[cite: 22].

---

## 🚀 Future Improvements
* **Remote IoT Alerts:** Integrate ESP32 Wi-Fi with Telegram Bot, WhatsApp, or MQTT dashboards for remote notifications and cloud data logging[cite: 26].
* **Weatherproof Enclosure:** Upgrade to a waterproof casing, tilt the rain plate for faster runoff, and use a waterproof ultrasonic sensor (`JSN-SR04T`)[cite: 26].
* **Backup Power:** Add a Li-Ion/LiPo battery with a mini solar charging module for grid-outage resilience[cite: 26].

---

## 👥 Authors — Kelompok 1 (Kelas 17.6A.07)
* **Mahmud Mohammad Sholeh** (17235006)
* **Erwin Pramudya** (17235107)
* **Nazril Ferdiansyah** (17235087)
* **Ricki Gilang Saputra** (17225118)
* **Fauzan Nurhamdani** (17268002)[cite: 1]

*Program Studi Teknologi Informasi (S1), Fakultas Teknik dan Informatika — Universitas Bina Sarana Informatika*[cite: 1]