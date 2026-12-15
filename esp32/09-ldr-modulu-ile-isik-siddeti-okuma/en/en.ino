// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Reading Light Intensity with the ESP32 LDR Module
// ─────────────────────────────────────────
// Reads the analog output (AO) of the LDR module with the 12-bit ADC and
// converts it to a 0-100 light percentage using the calibration values.
// The result is printed to the Serial Monitor (115200 baud) every 0.5 s.
//
// Pins:
//   GPIO 34 (classic ESP32) / GPIO 1 (ESP32-S2/S3) -> LDR module AO
//   LDR module VCC -> 3V3, GND -> GND

#if defined(CONFIG_IDF_TARGET_ESP32S2) || defined(CONFIG_IDF_TARGET_ESP32S3)
  const int LDR_PIN = 1;   // ESP32-S2/S3: ADC1_CH0
#else
  // Classic ESP32 DevKit V1: ADC1_CH6, input-only. GPIO 1 clashes with Serial TX here
  const int LDR_PIN = 34;
#endif

// Calibration: measure in your own room and enter the values here. On the LDR module the AO voltage
// (and raw) DROPS as the light gets brighter.
const int RAW_DARK  = 4000;  // Dark raw
const int RAW_LIGHT = 100;   // Light raw

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);  // Force 12-bit
  Serial.println("LDR Reading");
  Serial.println("-----------------------------");
}

void loop() {
  int raw = analogRead(LDR_PIN);
  // Clip to the calibration range, dark = 0%
  int clipped = constrain(raw, RAW_LIGHT, RAW_DARK);
  int percent = map(clipped, RAW_DARK, RAW_LIGHT, 0, 100);

  Serial.print("Raw: ");
  Serial.print(raw);
  Serial.print(" | Light: %");
  Serial.println(percent);

  delay(500);
}
