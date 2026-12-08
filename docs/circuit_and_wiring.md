# Circuit, Pinout & Implementation Guide

This guide aligns with **Section 2.2 (Proposed System)**, **Section 3.2 (Components and Tools)**, and **Section 4.2 (Implementation and Safety)** of [Smart_Irrigation_System_Project_Report.pdf](../Smart_Irrigation_System_Project_Report.pdf).

- **Software / App Used:** **Arduino IDE**

## 1. System Architecture Flow

```text
  +----------------------+        +------------------------------+
  | Soil-Moisture Sensor | -----> | Microcontroller              |
  | (in plant root zone) | Analog | (Arduino / ESP32)            |
  +----------------------+        +------------------------------+
             ^                       |                        |
             |                       | Compare reading        | (Optional)
     Water reaches soil              | with threshold         | Wi-Fi Dashboard
             |                       v                        v
  +----------------------+        +------------------------------+
  | Low-Voltage Pump /   | <----- | Relay / Driver Circuit       |
  | Valve + Tubing       | Power  | (Isolated & properly rated)  |
  +----------------------+        +------------------------------+
```

## 2. Components Required

| Component | Purpose |
| :--- | :--- |
| **Soil-moisture sensor** | Measures a signal associated with soil moisture near the plant root zone. |
| **Arduino or ESP32 microcontroller** | Reads sensor ADC values, compares with thresholds, and controls the output. |
| **Relay module / driver circuit** | Allows the low-current GPIO pin to switch the pump or valve safely. |
| **Low-voltage water pump or solenoid valve** | Delivers or stops water flow (e.g., 5V–12V DC submersible mini pump). |
| **Power supply** | Separate/suitably rated supply for microcontroller and pump/valve. |
| **Tubing and connections** | Directs water cleanly from reservoir to the plant or demonstration pot. |

## 3. Pin Connections

### Option A: Group Prototype Code (`src/arduino/smart_irrigation_prototype` — Arduino IDE)

| Module Pin | Arduino Pin | Notes |
| :--- | :--- | :--- |
| Soil Sensor `VCC` | `5V` | Power for moisture sensor module |
| Soil Sensor `GND` | `GND` | Common ground |
| Soil Sensor `AO` | `A3` | `sensorPin = A3` (`water = analogRead(sensorPin)`) |
| Relay `VCC` | `5V` | Relay coil power |
| Relay `GND` | `GND` | Common ground |
| Relay `IN` | `D6` | `relayPin = 6` (Active-LOW: `LOW` = Pump ON when `water < 550`, `HIGH` = Pump OFF) |

### Option B: Extended Arduino Sketch (`src/arduino/smart_irrigation_arduino`)

| Module Pin | Arduino Pin | Notes |
| :--- | :--- | :--- |
| Soil Sensor `AO` | `A0` | Averaged analog moisture reading (`0–1023`) |
| Relay `IN` | `D7` | Control signal (`RELAY_ACTIVE_LOW = true` by default) |
| Alert LED (`+`) | `D8` | Optional via `220 Ω` resistor (`-` to `GND`) |

### Option C: ESP32 DevKit (`src/esp32/smart_irrigation_esp32`)

| Module Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| Soil Sensor `VCC` | `3V3` | **Use 3.3V only** so `AO` does not exceed ESP32 `3.3V` ADC tolerance |
| Soil Sensor `GND` | `GND` | Common ground |
| Soil Sensor `AO` | `GPIO 34` | `ADC1` input-only pin (works cleanly alongside Wi-Fi) |
| Relay `VCC` | `VIN` (`5V`) or `3V3` | Match your relay module rating (many 5V relays require 5V coil power + 3.3V trigger check) |
| Relay `GND` | `GND` | Common ground |
| Relay `IN` | `GPIO 26` | Control signal |

> **Pump Wiring (Relay Output Side):** Connect the external DC power supply positive (`+`) lead through the relay `COM` and `NO` (*Normally Open*) terminals to the pump `+` lead, and connect pump `-` directly back to the external power supply `-`. Using `NO` guarantees the pump stays OFF if the microcontroller resets or loses power.

## 4. Safety Checklist (Before Powering On)

1. **Never drive a pump directly from a microcontroller pin** — always use a rated relay or MOSFET driver.
2. **Keep water away from electronics** — place the microcontroller, relay, and power supply in a dry, elevated area away from tubing joints and the water reservoir.
3. **Verify polarity and voltage ratings** before turning on power.
4. **Use a low-voltage DC pump** for prototype/classroom demonstration instead of AC mains pumps.
5. **Calibrate before regular use** — run dry, moist, and wet checks as detailed in [testing_and_observation_sheet.md](testing_and_observation_sheet.md).
