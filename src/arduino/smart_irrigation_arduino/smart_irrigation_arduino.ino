/*
 * Smart Irrigation System — Arduino Sketch
 * Course: Innovation & Design Thinking Lab (AID 151)
 * Department of Applied Sciences, GNIOT, Greater Noida
 *
 * Implements the 4-stage feedback loop from the project report:
 *   1. SENSE  - Read soil-moisture sensor (averaged analog samples)
 *   2. DECIDE - Compare reading with calibrated dry/target moisture thresholds
 *   3. ACT    - Switch pump/valve ON via rated relay/driver when dry, OFF at target
 *   4. REPEAT - Wait and re-check soil condition continuously
 *
 * Hardware Connections (Arduino Uno / Nano):
 *   - Soil Moisture Sensor AO  -> A0
 *   - Relay Module IN          -> D7 (drives low-voltage water pump or solenoid valve)
 *   - Status LED (on-board)    -> LED_BUILTIN (D13): ON when pump is active
 *   - Dry Alert LED (optional) -> D8 (via 220-ohm resistor)
 *
 * Safety Note (Report Section 4.2):
 *   Never power a pump or valve directly from an Arduino I/O pin. Always use
 *   a properly rated relay module or transistor/MOSFET driver with external power
 *   and keep water away from exposed electronic connections.
 */

// -------------------- Pin Configuration --------------------
const int SENSOR_PIN     = A0;
const int RELAY_PIN      = 7;
const int ALERT_LED_PIN  = 8;
const int STATUS_LED_PIN = LED_BUILTIN;

// -------------------- Relay Polarity -----------------------
// Most hobby 5V relay modules are active-LOW (LOW = relay energized / pump ON).
// Set to false if your relay or MOSFET driver is active-HIGH.
const bool RELAY_ACTIVE_LOW = true;

// -------------------- Calibration & Thresholds -------------
// Calibrate these raw ADC values (0..1023) for your specific sensor and soil:
//   - Measure in dry soil (or dry air) -> DRY_RAW_VALUE
//   - Measure in saturated wet soil    -> WET_RAW_VALUE
const int DRY_RAW_VALUE = 850;
const int WET_RAW_VALUE = 320;

// Hysteresis thresholds in moisture percentage (0% = dry, 100% = wet)
// Pump starts when moisture <= MOISTURE_ON_THRESHOLD
// Pump stops  when moisture >= MOISTURE_OFF_THRESHOLD
const int MOISTURE_ON_THRESHOLD  = 35;
const int MOISTURE_OFF_THRESHOLD = 60;

// -------------------- Timing & Safety ----------------------
const int           SAMPLE_COUNT       = 10;
const unsigned long SAMPLE_DELAY_MS    = 50;
const unsigned long CHECK_INTERVAL_MS  = 2000;   // Loop interval (ms)
const unsigned long MAX_PUMP_RUN_MS    = 30000;  // Safety cap: 30s max continuous watering
const unsigned long COOLDOWN_MS        = 10000;  // Wait 10s after safety cutoff

// -------------------- State Variables ----------------------
bool          pumpActive        = false;
bool          safetyCooldown    = false;
unsigned long pumpStartTimeMs   = 0;
unsigned long cooldownStartMs   = 0;

void setPumpState(bool turnOn) {
  if (turnOn && !pumpActive) {
    pumpStartTimeMs = millis();
  }
  pumpActive = turnOn;

  int relayLevel = RELAY_ACTIVE_LOW ? (turnOn ? LOW : HIGH)
                                    : (turnOn ? HIGH : LOW);
  digitalWrite(RELAY_PIN, relayLevel);
  digitalWrite(STATUS_LED_PIN, turnOn ? HIGH : LOW);
}

int readAveragedRawSensor() {
  long total = 0;
  for (int i = 0; i < SAMPLE_COUNT; i++) {
    total += analogRead(SENSOR_PIN);
    delay(SAMPLE_DELAY_MS);
  }
  return (int)(total / SAMPLE_COUNT);
}

int mapRawToMoisturePercent(int rawValue) {
  if (DRY_RAW_VALUE == WET_RAW_VALUE) {
    return 0;
  }
  // Capacitive and resistive analog modules typically produce higher ADC values
  // when dry and lower values when wet. Clamp into [0, 100].
  int pct = map(rawValue, DRY_RAW_VALUE, WET_RAW_VALUE, 0, 100);
  return constrain(pct, 0, 100);
}

const char* classifySoilCondition(int moisturePct) {
  if (moisturePct <= MOISTURE_ON_THRESHOLD) {
    return "Dry";
  } else if (moisturePct < MOISTURE_OFF_THRESHOLD) {
    return "Moist";
  }
  return "Wet";
}

void setup() {
  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(ALERT_LED_PIN, OUTPUT);
  pinMode(STATUS_LED_PIN, OUTPUT);

  // Ensure pump starts OFF before beginning readings
  setPumpState(false);
  digitalWrite(ALERT_LED_PIN, LOW);

  Serial.println(F("=================================================="));
  Serial.println(F("   Smart Irrigation System - Arduino Controller   "));
  Serial.println(F("=================================================="));
  Serial.print(F("Calibration: DRY_RAW="));
  Serial.print(DRY_RAW_VALUE);
  Serial.print(F(", WET_RAW="));
  Serial.println(WET_RAW_VALUE);
  Serial.print(F("Thresholds : Start <= "));
  Serial.print(MOISTURE_ON_THRESHOLD);
  Serial.print(F("% | Stop >= "));
  Serial.print(MOISTURE_OFF_THRESHOLD);
  Serial.println(F("%"));
  Serial.println(F("RawADC | Moisture% | Condition | Pump | Note"));
  Serial.println(F("--------------------------------------------------"));
}

void loop() {
  unsigned long now = millis();

  // Check if recovering from safety max-run cooldown
  if (safetyCooldown) {
    if (now - cooldownStartMs >= COOLDOWN_MS) {
      safetyCooldown = false;
    }
  }

  // 1. SENSE
  int rawValue    = readAveragedRawSensor();
  int moisturePct = mapRawToMoisturePercent(rawValue);
  const char* condition = classifySoilCondition(moisturePct);

  digitalWrite(ALERT_LED_PIN, (moisturePct <= MOISTURE_ON_THRESHOLD) ? HIGH : LOW);

  // 2. DECIDE & 3. ACT
  const char* note = "Monitoring";

  if (safetyCooldown) {
    setPumpState(false);
    note = "Safety cooldown active (check water/sensor)";
  } else if (!pumpActive && moisturePct <= MOISTURE_ON_THRESHOLD) {
    setPumpState(true);
    note = "Soil dry -> watering started";
  } else if (pumpActive && moisturePct >= MOISTURE_OFF_THRESHOLD) {
    setPumpState(false);
    note = "Target moisture reached -> watering stopped";
  } else if (pumpActive && (now - pumpStartTimeMs >= MAX_PUMP_RUN_MS)) {
    setPumpState(false);
    safetyCooldown = true;
    cooldownStartMs = now;
    note = "Max pump runtime reached -> safety cutoff";
  } else if (pumpActive) {
    note = "Watering in progress";
  }

  // Serial log formatted to support Observation Table recording
  Serial.print(rawValue);
  Serial.print(F("    | "));
  Serial.print(moisturePct);
  Serial.print(F("%       | "));
  Serial.print(condition);
  Serial.print(F("     | "));
  Serial.print(pumpActive ? F("ON ") : F("OFF"));
  Serial.print(F("  | "));
  Serial.println(note);

  // 4. REPEAT
  delay(CHECK_INTERVAL_MS);
}
