// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Touch to Light with the Deneyap Kart: LED with a Touch Pin and Aluminium Foil
// ─────────────────────────────────────────
// Touch the wire in pin A0 (touch T0) or the aluminium foil at its end and
// the board's LED turns on; take your hand away and it turns off. At
// startup the untouched value of the pin is measured (calibration) and a
// touch is detected by how far the value moves from it. The Serial Monitor
// (115200) shows the values. The Kart G has no touch pins.
//
// Pins:
//   A0 (T0) -> Jumper wire + aluminium foil
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_LED = LED_BUILTIN;
// On the Deneyap Kart the LED lights with LOW (common anode)
#ifdef ARDUINO_DYDK
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;
#else
const uint8_t LED_ON = HIGH;
const uint8_t LED_OFF = LOW;
#endif
#if SOC_TOUCH_SENSOR_SUPPORTED
// T0 is the pin of touch channel 0; on the 1A v2 it is A0 (GPIO4). The Deneyap package knows the
// right pin for each board. The ESP32-C3 chip of the Kart G has no touch, so these lines are
// skipped there.
const uint8_t PIN_TOUCH = T0;
#endif

// ============ SETTINGS ============
const int THRESHOLD_PERCENT = 20;         // Touch threshold (%)
const int CALIBRATION_READS = 16;         // Calibration readings
const unsigned long READ_MS = 50;         // Time between readings (ms)

uint32_t baseline = 0;                    // Untouched value
bool touched = false;                     // Is it being touched now

// Reads the touch value. Returns 0 on the Kart G, which has no touch.
uint32_t readTouch() {
#if SOC_TOUCH_SENSOR_SUPPORTED
  return touchRead(PIN_TOUCH);
#else
  return 0;
#endif
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // Start with the LED off
#if SOC_TOUCH_SENSOR_SUPPORTED
  // Calibration: take a few readings without touching the pin, their average is the baseline.
  Serial.println("Calibrating, do not touch the wire");
  uint32_t sum = 0;
  for (int i = 0; i < CALIBRATION_READS; i++) {
    sum += readTouch();
    delay(20);
  }
  baseline = sum / CALIBRATION_READS;
  Serial.print("Baseline: ");
  Serial.println(baseline);
#endif
}

void loop() {
  if (baseline == 0) {                    // No touch (Kart G)
    Serial.println("This board has no touch pins");
    delay(5000);
    return;
  }

  uint32_t value = readTouch();
  // A touch changes the value: it rises on the 1A v2, Kart v2, Mini and Mini v2 and falls on the
  // Deneyap Kart and 1A. So we look at the size of the change, not its direction.
  uint32_t change = value > baseline ? value - baseline : baseline - value;
  bool now = change > baseline * THRESHOLD_PERCENT / 100;

  if (now != touched) {                   // Only when it changes
    touched = now;
    digitalWrite(PIN_LED, touched ? LED_ON : LED_OFF);
    if (touched) {
      Serial.print("Touched, value: ");
      Serial.println(value);
    } else {
      Serial.println("Released");
    }
  }
  delay(READ_MS);
}
