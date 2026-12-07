# Calibration & Prototype Testing Sheet

This sheet implements **Section 4.1 (Methodology)**, **Section 4.3 (Suggested Testing Plan)**, and **Section 5.1 (Observation Table for Prototype Testing)** of the project report.

## 1. Sensor Calibration Procedure

1. Insert the soil-moisture sensor at a consistent depth near the plant root zone (keep placement consistent across trials).
2. Open the Serial Monitor (`9600` baud for Arduino, `115200` baud for ESP32).
3. Record the **Raw ADC** reading in:
   - **Dry soil** -> update `DRY_RAW_VALUE` in the `.ino` sketch.
   - **Saturated wet soil** -> update `WET_RAW_VALUE` in the `.ino` sketch.
4. Adjust `MOISTURE_ON_THRESHOLD` (pump starts) and `MOISTURE_OFF_THRESHOLD` (pump stops) for the plant and soil type being tested.

## 2. Prototype Testing Plan

| Test Condition | Record | Purpose |
| :--- | :--- | :--- |
| **Dry soil** | Sensor reading and pump state | Verify watering starts below the lower threshold. |
| **Moist soil** | Sensor reading and pump state | Verify pump stays off when moisture is sufficient. |
| **Wet soil** | Sensor reading and pump state | Verify the system avoids unnecessary pumping. |
| **Repeated trials** | Response consistency and any failures | Evaluate reliability and repeatability. |
| **Comparison trial** | Water used by sensor-based vs. timer-based methods under comparable conditions | Estimate water savings from recorded measurements. |

## 3. Observation Table for Prototype Testing

> Note: As stated in Chapter 5 of the project report, experimental values should be recorded during live prototype trials rather than assumed in advance.

| Trial | Soil Condition | Sensor Reading (Raw / %) | Pump State (ON / OFF) | Observation |
| :---: | :--- | :--- | :--- | :--- |
| **1** | Dry | *To be recorded* | *To be recorded* | *To be completed during testing.* |
| **2** | Moist | *To be recorded* | *To be recorded* | *To be completed during testing.* |
| **3** | Wet | *To be recorded* | *To be recorded* | *To be completed during testing.* |
| **4** | Repeated condition | *To be recorded* | *To be recorded* | *To be completed during testing.* |
