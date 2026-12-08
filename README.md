# Smart Irrigation System

**Innovation & Design Thinking Lab (`AID 151`) — Project Repository**  
Department of Applied Sciences, **Greater Noida Institute of Technology Engg. Institute (GNIOT)**, Greater Noida  
Affiliated to **Dr. A.P.J. Abdul Kalam Technical University (AKTU), Lucknow** | Session 2026–2027

---

## Project Overview

The **Smart Irrigation System** is an automated plant-watering system driven by real-time **soil-moisture feedback** instead of a fixed timer schedule. A soil-moisture sensor continuously checks soil conditions near the plant root zone, a microcontroller (**Arduino** / **ESP32**) compares readings against a moisture threshold, and a relay switches a low-voltage water pump or valve **ON** when watering is needed and **OFF** once the target condition is reached.

- **Software / IDE Used:** **Arduino IDE**

### System Flow (*At a Glance*)

```text
  1. SENSE                 2. DECIDE                 3. ACT                    4. REPEAT
+-------------------+    +--------------------+    +--------------------+    +--------------------+
| Soil-moisture     | -> | Microcontroller    | -> | Pump / valve ON    | -> | Re-read sensor so  |
| sensor reads soil |    | (Arduino / ESP32)  |    | via relay when dry |    | watering stops at  |
| condition         |    | compares threshold |    | and OFF at target  |    | target moisture    |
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
├── Smart_Irrigation_System_Project_Report.pdf          # Complete 22-page project report (with GitHub QR page)
├── GitHub_Repo_QR.png                                  # Scannable QR code for this GitHub repository
├── src/
│   ├── arduino/
│   │   ├── smart_irrigation_prototype/
│   │   │   └── smart_irrigation_prototype.ino          # Prototype Arduino IDE sketch (Sensor A3, Relay D6, threshold 550)
│   │   └── smart_irrigation_arduino/
│   │       └── smart_irrigation_arduino.ino            # Extended Arduino sketch (hysteresis + safety cutoff)
│   └── esp32/smart_irrigation_esp32/
│       └── smart_irrigation_esp32.ino                  # ESP32 controller + optional Wi-Fi web dashboard
├── docs/
│   ├── circuit_and_wiring.md                           # Pin connections, architecture, and safety checklist
│   └── testing_and_observation_sheet.md                # Calibration guide and prototype observation sheet
└── README.md
```

---

## Hardware & Software Components

- **Development App:** **Arduino IDE**
- **Soil-Moisture Sensor** — Reads soil condition near the plant root zone (`A3` in the prototype sketch).
- **Microcontroller (Arduino or ESP32)** — Reads analog values (`9600` baud serial telemetry), compares with threshold (`< 550` in the prototype sketch), and switches the relay.
- **Relay / Driver Circuit** — Active-LOW relay module connected on pin `D6` (`LOW` = Pump ON, `HIGH` = Pump OFF) to safely switch the pump.
- **Low-Voltage Water Pump or Solenoid Valve** — Delivers or stops water flow.
- **Power Supply & Tubing** — Supplies appropriate power and directs water to the plant.
- **Optional Wi-Fi Dashboard (ESP32)** — Serves a live local webpage (`/`) and JSON endpoint (`/api/status`) for remote monitoring.

---

## Quick Start (Arduino IDE)

1. **Wire the hardware** following [docs/circuit_and_wiring.md](docs/circuit_and_wiring.md) (soil sensor on `A3`, active-LOW relay on pin `6`, pump powered via relay rather than directly from a GPIO pin).
2. **Open in Arduino IDE:**
   - **Group Prototype Code:** Open [src/arduino/smart_irrigation_prototype/smart_irrigation_prototype.ino](src/arduino/smart_irrigation_prototype/smart_irrigation_prototype.ino), select your Arduino board & COM port in **Arduino IDE**, and click **Upload**. Open **Serial Monitor** at `9600` baud to inspect live `water` readings.
   - **Extended Arduino Version (optional):** [src/arduino/smart_irrigation_arduino/smart_irrigation_arduino.ino](src/arduino/smart_irrigation_arduino/smart_irrigation_arduino.ino) adds multi-sample averaging, hysteresis thresholds, and a 30-second max runtime safety cutoff.
   - **ESP32 + Wi-Fi Dashboard Version (optional):** [src/esp32/smart_irrigation_esp32/smart_irrigation_esp32.ino](src/esp32/smart_irrigation_esp32/smart_irrigation_esp32.ino) adds an optional local HTTP monitoring dashboard (`115200` baud).
3. **Calibrate & test:** Follow [docs/testing_and_observation_sheet.md](docs/testing_and_observation_sheet.md) to verify sensor readings and pump state under dry, moist, wet, and repeated trials.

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
