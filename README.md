# Smart Irrigation System

**Innovation & Design Thinking Lab (`AID 151`) — Project Repository**  
Department of Applied Sciences, **Greater Noida Institute of Technology Engg. Institute (GNIOT)**, Greater Noida  
Affiliated to **Dr. A.P.J. Abdul Kalam Technical University (AKTU), Lucknow** | Session 2026–2027

---

## Project Overview

The **Smart Irrigation System** proposes an automated plant-watering approach driven by real-time **soil-moisture feedback** instead of a fixed timer schedule. A soil-moisture sensor continuously checks soil conditions near the plant root zone, a microcontroller (**Arduino** or **ESP32**) compares readings against calibrated hysteresis thresholds, and a properly rated relay/driver switches a low-voltage water pump or valve **ON** when the soil is dry and **OFF** once the target moisture condition is reached.

### System Flow (*At a Glance*)

```text
  1. SENSE                 2. DECIDE                 3. ACT                    4. REPEAT
+-------------------+    +--------------------+    +--------------------+    +--------------------+
| Soil-moisture     | -> | Microcontroller    | -> | Pump / valve ON    | -> | Re-read sensor so  |
| sensor reads soil |    | (Arduino / ESP32)  |    | when soil is dry,  |    | watering stops at  |
| condition         |    | compares threshold |    | OFF at target      |    | target moisture    |
+-------------------+    +--------------------+    +--------------------+    +--------------------+
```

---

## Team & Guidance

- **Faculty Guide:** Dr. Firasat Husain
- **Dean First Year:** Dr. Mandhir Verma

| S. No. | Student Name | College ID |
| :---: | :--- | :---: |
| 1 | Arpana Gupta | `2601523` |
| 2 | Shiva Chaurasiya | `2601823` |
| 3 | Rohan Ronit Gadhwal | `2602280` |
| 4 | Saksham Yadav | `2601155` |
| 5 | Tisha Jaiswal | `2602130` |
| 6 | Riya Singh | `2601409` |
| 7 | Rishu Kumar | `2600409` |

---

## Repository Structure

```text
Smart-Irrigation-System/
├── Smart_Irrigation_System_Project_Report_Final.pdf    # Original 21-page project report
├── Smart_Irrigation_System_Project_Report_With_QR.pdf  # Complete report with GitHub QR page appended (p. 22)
├── src/
│   ├── arduino/smart_irrigation_arduino/
│   │   └── smart_irrigation_arduino.ino                # Arduino Uno/Nano soil-moisture feedback controller
│   └── esp32/smart_irrigation_esp32/
│       └── smart_irrigation_esp32.ino                  # ESP32 controller + optional Wi-Fi web dashboard
├── docs/
│   ├── circuit_and_wiring.md                           # Pin connections, architecture, and safety checklist
│   └── testing_and_observation_sheet.md                # Calibration guide and prototype observation sheet
├── qr/
│   ├── GitHub_Repo_QR.png                              # Scannable QR code for this GitHub repository
│   └── GitHub_Repo_QR_Page.pdf                         # Standalone printable QR page (last page attachment)
└── README.md
```

---

## Hardware Components

- **Soil-Moisture Sensor** — Reads soil condition near the plant root zone.
- **Microcontroller (Arduino Uno/Nano or ESP32)** — Performs averaged ADC sampling, threshold comparison, and safety timeout enforcement.
- **Relay / Driver Circuit** — Safely isolates and switches the pump/valve load.
- **Low-Voltage Water Pump or Solenoid Valve** — Delivers or stops water flow.
- **Power Supply & Tubing** — Supplies appropriate power and directs water to the plant.
- **Optional Wi-Fi Dashboard (ESP32)** — Serves a live local webpage (`/`) and JSON endpoint (`/api/status`) for remote monitoring.

---

## Quick Start

1. **Wire the hardware** following [docs/circuit_and_wiring.md](docs/circuit_and_wiring.md) (always use a rated relay/driver and keep water away from exposed electronics).
2. **Upload firmware:**
   - **Arduino:** Open `src/arduino/smart_irrigation_arduino/smart_irrigation_arduino.ino` in the Arduino IDE, select your board/port, and upload (`9600` baud Serial Monitor).
   - **ESP32:** Open `src/esp32/smart_irrigation_esp32/smart_irrigation_esp32.ino`, optionally set `WIFI_SSID` and `WIFI_PASSWORD`, and upload (`115200` baud Serial Monitor).
3. **Calibrate & test:** Follow [docs/testing_and_observation_sheet.md](docs/testing_and_observation_sheet.md) to set `DRY_RAW_VALUE`, `WET_RAW_VALUE`, and your hysteresis thresholds (`MOISTURE_ON_THRESHOLD` / `MOISTURE_OFF_THRESHOLD`), then record observations under dry, moist, wet, and repeated trials.

---

## Future Scope

- Integrate rain and temperature/humidity sensors for smarter weather-aware scheduling.
- Add mobile push alerts and long-term cloud/SD data logging.
- Expand to multi-zone irrigation with independent plant moisture thresholds.
- Conduct controlled comparison trials against timer-based irrigation to quantify water savings.

---

## References

1. Food and Agriculture Organization of the United Nations (FAO), *"Water for Sustainable Food and Agriculture,"* Rome, Italy, 2017.
2. Arduino Documentation — [https://docs.arduino.cc/](https://docs.arduino.cc/)
3. Espressif Systems, *ESP32 Series Datasheet* — [https://www.espressif.com/](https://www.espressif.com/)
4. Food and Agriculture Organization of the United Nations (FAO), *"The State of the World's Land and Water Resources for Food and Agriculture,"* 2021.
