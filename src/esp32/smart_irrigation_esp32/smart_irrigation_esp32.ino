/*
 * Smart Irrigation System — ESP32 Sketch (with Optional Wi-Fi Dashboard)
 * Course: Innovation & Design Thinking Lab (AID 151)
 * Department of Applied Sciences, GNIOT, Greater Noida
 *
 * Implements soil-moisture feedback control plus an optional local HTTP
 * dashboard when Wi-Fi credentials are configured (Report Sections 1.4, 2.2, 3.2).
 * If Wi-Fi is not configured or unavailable, the controller continues running
 * offline without interruption.
 *
 * Hardware Connections (ESP32 DevKit v1):
 *   - Soil Moisture Sensor AO -> GPIO 34 (ADC1 input-only; safe with Wi-Fi)
 *   - Relay Module IN         -> GPIO 26 (active-LOW or active-HIGH configurable)
 *   - Built-in Status LED     -> GPIO 2  (ON when pump is active)
 *
 * Important Hardware Notes:
 *   - Power the soil-moisture sensor from 3.3V when using ESP32 ADC pins
 *     (ESP32 GPIOs are 3.3V logic and not 5V tolerant).
 *   - Use an appropriately rated relay/driver and separate pump power supply
 *     (Report Section 4.2).
 */

#include <WiFi.h>
#include <WebServer.h>

// -------------------- Optional Wi-Fi Credentials -----------
// Replace with your Wi-Fi network credentials for remote dashboard monitoring.
// Leave as "YOUR_WIFI_SSID" to run offline without Wi-Fi.
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// -------------------- Pin Configuration --------------------
const int SENSOR_PIN     = 34;  // ADC1_CH6 (safe while Wi-Fi is enabled)
const int RELAY_PIN      = 26;
const int STATUS_LED_PIN = 2;

// -------------------- Relay Polarity -----------------------
const bool RELAY_ACTIVE_LOW = true;

// -------------------- Calibration & Thresholds -------------
// ESP32 ADC is 12-bit (0..4095). Calibrate with your soil and sensor at 3.3V.
const int DRY_RAW_VALUE = 3400;
const int WET_RAW_VALUE = 1400;

const int MOISTURE_ON_THRESHOLD  = 35;  // Start watering at or below 35%
const int MOISTURE_OFF_THRESHOLD = 60;  // Stop watering at or above 60%

// -------------------- Timing & Safety ----------------------
const int           SAMPLE_COUNT       = 10;
const unsigned long SAMPLE_DELAY_MS    = 30;
const unsigned long CHECK_INTERVAL_MS  = 2000;
const unsigned long MAX_PUMP_RUN_MS    = 30000;
const unsigned long COOLDOWN_MS        = 10000;
const unsigned long WIFI_TIMEOUT_MS    = 10000;

// -------------------- State Variables ----------------------
WebServer server(80);
bool          wifiEnabled     = false;
bool          pumpActive      = false;
bool          safetyCooldown  = false;
int           lastRawValue    = 0;
int           lastMoisturePct = 0;
String        lastCondition   = "Unknown";
String        lastStatusNote  = "Initializing";
unsigned long lastSampleMs    = 0;
unsigned long pumpStartTimeMs = 0;
unsigned long cooldownStartMs = 0;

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
  int pct = map(rawValue, DRY_RAW_VALUE, WET_RAW_VALUE, 0, 100);
  return constrain(pct, 0, 100);
}

String classifySoilCondition(int moisturePct) {
  if (moisturePct <= MOISTURE_ON_THRESHOLD) return "Dry";
  if (moisturePct < MOISTURE_OFF_THRESHOLD) return "Moist";
  return "Wet";
}

void updateIrrigationControl() {
  unsigned long now = millis();

  if (safetyCooldown && (now - cooldownStartMs >= COOLDOWN_MS)) {
    safetyCooldown = false;
  }

  // 1. SENSE
  lastRawValue    = readAveragedRawSensor();
  lastMoisturePct = mapRawToMoisturePercent(lastRawValue);
  lastCondition   = classifySoilCondition(lastMoisturePct);

  // 2. DECIDE & 3. ACT
  if (safetyCooldown) {
    setPumpState(false);
    lastStatusNote = "Safety cooldown active (check water/sensor)";
  } else if (!pumpActive && lastMoisturePct <= MOISTURE_ON_THRESHOLD) {
    setPumpState(true);
    lastStatusNote = "Soil dry -> watering started";
  } else if (pumpActive && lastMoisturePct >= MOISTURE_OFF_THRESHOLD) {
    setPumpState(false);
    lastStatusNote = "Target moisture reached -> watering stopped";
  } else if (pumpActive && (now - pumpStartTimeMs >= MAX_PUMP_RUN_MS)) {
    setPumpState(false);
    safetyCooldown = true;
    cooldownStartMs = now;
    lastStatusNote = "Max pump runtime reached -> safety cutoff";
  } else if (pumpActive) {
    lastStatusNote = "Watering in progress";
  } else {
    lastStatusNote = "Monitoring";
  }

  Serial.printf("Raw=%d | Moisture=%d%% | Soil=%s | Pump=%s | %s\n",
                lastRawValue,
                lastMoisturePct,
                lastCondition.c_str(),
                pumpActive ? "ON" : "OFF",
                lastStatusNote.c_str());
}

void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta charset='utf-8'>"
                "<meta name='viewport' content='width=device-width,initial-scale=1'>"
                "<meta http-equiv='refresh' content='3'>"
                "<title>Smart Irrigation Monitor</title>"
                "<style>"
                "body{font-family:system-ui,sans-serif;max-width:520px;margin:32px auto;padding:0 16px;background:#f4f8f6;color:#143029}"
                ".card{background:#fff;border-radius:12px;padding:20px;box-shadow:0 2px 10px rgba(0,0,0,.08);border-top:5px solid #0b4d3c}"
                "h1{font-size:1.3rem;margin:0 0 12px;color:#0b4d3c}"
                ".row{display:flex;justify-content:space-between;padding:10px 0;border-bottom:1px solid #e6eeeb}"
                ".badge{padding:3px 10px;border-radius:999px;font-weight:600;font-size:.9rem}"
                ".on{background:#d1fae5;color:#065f46}.off{background:#e5e7eb;color:#374151}"
                ".note{margin-top:14px;font-size:.9rem;color:#355e54}"
                "</style></head><body><div class='card'>"
                "<h1>Smart Irrigation System (ESP32)</h1>"
                "<div class='row'><span>Soil Moisture</span><strong>" + String(lastMoisturePct) + "% (ADC " + String(lastRawValue) + ")</strong></div>"
                "<div class='row'><span>Soil Condition</span><strong>" + lastCondition + "</strong></div>"
                "<div class='row'><span>Pump / Valve</span><span class='badge " + String(pumpActive ? "on'>ON" : "off'>OFF") + "</span></div>"
                "<div class='row'><span>Thresholds</span><span>Start &le; " + String(MOISTURE_ON_THRESHOLD) + "% | Stop &ge; " + String(MOISTURE_OFF_THRESHOLD) + "%</span></div>"
                "<div class='note'>Status: " + lastStatusNote + "</div>"
                "</div></body></html>";
  server.send(200, "text/html", html);
}

void handleApiStatus() {
  String json = "{";
  json += "\"raw_adc\":" + String(lastRawValue) + ",";
  json += "\"moisture_percent\":" + String(lastMoisturePct) + ",";
  json += "\"soil_condition\":\"" + lastCondition + "\",";
  json += "\"pump_active\":" + String(pumpActive ? "true" : "false") + ",";
  json += "\"on_threshold\":" + String(MOISTURE_ON_THRESHOLD) + ",";
  json += "\"off_threshold\":" + String(MOISTURE_OFF_THRESHOLD) + ",";
  json += "\"note\":\"" + lastStatusNote + "\"";
  json += "}";
  server.send(200, "application/json", json);
}

void setupWiFiIfConfigured() {
  if (String(WIFI_SSID) == "YOUR_WIFI_SSID" || strlen(WIFI_SSID) == 0) {
    Serial.println("Wi-Fi SSID not configured; running in standalone offline mode.");
    return;
  }

  Serial.printf("Connecting to Wi-Fi '%s'...\n", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startAttempt < WIFI_TIMEOUT_MS)) {
    delay(250);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    wifiEnabled = true;
    Serial.print("Wi-Fi connected! Dashboard URL: http://");
    Serial.println(WiFi.localIP());
    server.on("/", handleRoot);
    server.on("/api/status", handleApiStatus);
    server.begin();
  } else {
    Serial.println("Wi-Fi connection timed out; continuing in standalone offline mode.");
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(STATUS_LED_PIN, OUTPUT);
  setPumpState(false);

  Serial.println("==================================================");
  Serial.println("   Smart Irrigation System - ESP32 Controller     ");
  Serial.println("==================================================");

  setupWiFiIfConfigured();
  updateIrrigationControl();
  lastSampleMs = millis();
}

void loop() {
  if (wifiEnabled) {
    server.handleClient();
  }

  // 4. REPEAT on schedule
  if (millis() - lastSampleMs >= CHECK_INTERVAL_MS) {
    lastSampleMs = millis();
    updateIrrigationControl();
  }
}
