/*
 * ESP32 3S Lithium EV BMS Diagnostic Node (Per-Cell Voltage + Delta-V + Cutoff Relay)
 * Open-Source Starter Firmware by Avesh Technologies (https://aveshtech.in)
 * Hardware Kit: https://aveshtech.in/projects/smart-ev-battery-management-bms-node/
 */

#define PIN_V1    34
#define PIN_V2    35
#define PIN_V3    32
#define RELAY_PIN 26

// Divider multipliers matching R_top / R_bot hardware
const float SCALE_V1 = 1.50f;
const float SCALE_V2 = 3.00f;
const float SCALE_V3 = 4.90f;

const float CELL_MIN_V      = 3.10f;
const float CELL_MAX_V      = 4.22f;
const float MAX_IMBALANCE_V = 0.15f;

float readVoltage(uint8_t pin, float scale) {
  long sumMv = 0;
  for (int i = 0; i < 16; i++) {
    sumMv += analogReadMilliVolts(pin);
    delay(2);
  }
  return ((sumMv / 16.0f) / 1000.0f) * scale;
}

int estimateSoC(float packV) {
  float pct = (packV - 9.6f) * 100.0f / (12.6f - 9.6f);
  return constrain((int)pct, 0, 100);
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Load connected
  Serial.println("Avesh Tech 3S EV BMS Node Initialized.");
}

void loop() {
  float v1 = readVoltage(PIN_V1, SCALE_V1);
  float v2 = readVoltage(PIN_V2, SCALE_V2);
  float v3 = readVoltage(PIN_V3, SCALE_V3);

  float c1 = v1;
  float c2 = max(0.0f, v2 - v1);
  float c3 = max(0.0f, v3 - v2);

  float cMin = min(c1, min(c2, c3));
  float cMax = max(c1, max(c2, c3));
  float deltaV = cMax - cMin;

  bool fault = (cMin < CELL_MIN_V) || (cMax > CELL_MAX_V) || (deltaV > MAX_IMBALANCE_V);
  digitalWrite(RELAY_PIN, fault ? HIGH : LOW);

  Serial.printf("C1: %.2fV | C2: %.2fV | C3: %.2fV | Pack: %.2fV (%d%%) | dV: %.2fV | %s\n",
                c1, c2, c3, v3, estimateSoC(v3), deltaV, fault ? "FAULT CUTOFF" : "OK");
  delay(2000);
}
