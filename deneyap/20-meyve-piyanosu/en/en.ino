// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Fruit Piano with the Deneyap Kart: C D E F with Touch Pins and a Passive Buzzer
// ─────────────────────────────────────────
// Connect four fruits to four touch pins (T0-T3, A0-A3 on the 1A v2) with
// jumper wires. Touch a fruit and the passive buzzer plays its note (C, D,
// E, F) and the LED lights; take your hand away and it stops. At startup
// the untouched value of each pin is measured. The Serial Monitor (115200)
// shows the frequency of the note. The Kart G has no touch pins.
//
// Pins:
//   A0 (T0) -> 1st fruit (C)
//   A1 (T1) -> 2nd fruit (D)
//   A2 (T2) -> 3rd fruit (E)
//   A3 (T3) -> 4th fruit (F)
//   D0          -> Passive buzzer +
//   GND         -> Passive buzzer -
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_BUZZER = D0;
const uint8_t PIN_LED = LED_BUILTIN;
// On the Deneyap Kart the LED lights with LOW (common anode)
#ifdef ARDUINO_DYDK
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;
#else
const uint8_t LED_ON = HIGH;
const uint8_t LED_OFF = LOW;
#endif

const int KEY_COUNT = 4;                  // Number of fruits
#if SOC_TOUCH_SENSOR_SUPPORTED
const uint8_t TOUCH_PINS[KEY_COUNT] = {T0, T1, T2, T3};   // Touch pins
#endif
const unsigned int NOTES[KEY_COUNT] = {262, 294, 330, 349};  // C D E F (Hz)

// ============ SETTINGS ============
const int THRESHOLD_PERCENT = 20;         // Touch threshold (%)
const int CALIBRATION_READS = 16;         // Calibration readings
const unsigned long READ_MS = 20;         // Time between scans (ms)

uint32_t baseline[KEY_COUNT];             // Untouched values
int playing = -1;                         // Fruit playing, -1 none

// Reads the touch value of one pin. Returns 0 on the Kart G, which has no touch.
uint32_t readTouch(int key) {
#if SOC_TOUCH_SENSOR_SUPPORTED
  return touchRead(TOUCH_PINS[key]);
#else
  (void)key;
  return 0;
#endif
}

// Returns the index of the first touched fruit, or -1 if none.
int findTouchedKey() {
  for (int i = 0; i < KEY_COUNT; i++) {
    uint32_t value = readTouch(i);
    uint32_t change = value > baseline[i] ? value - baseline[i] : baseline[i] - value;
    if (change > baseline[i] * THRESHOLD_PERCENT / 100) return i;
  }
  return -1;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // Start with the LED off
#if SOC_TOUCH_SENSOR_SUPPORTED
  // Calibration: take a few readings from each pin without touching, the averages are the
  // baselines.
  Serial.println("Calibrating, do not touch the fruits");
  for (int i = 0; i < KEY_COUNT; i++) {
    uint32_t sum = 0;
    for (int n = 0; n < CALIBRATION_READS; n++) {
      sum += readTouch(i);
      delay(5);
    }
    baseline[i] = sum / CALIBRATION_READS;
  }
  Serial.println("Ready, touch a fruit");
#endif
}

void loop() {
  if (baseline[0] == 0) {                 // No touch (Kart G)
    Serial.println("This board has no touch pins");
    delay(5000);
    return;
  }

  int key = findTouchedKey();
  if (key != playing) {                   // Only when it changes
    playing = key;
    if (key < 0) {
      noTone(PIN_BUZZER);
      digitalWrite(PIN_LED, LED_OFF);
    } else {
      tone(PIN_BUZZER, NOTES[key]);       // The note plays until stopped
      digitalWrite(PIN_LED, LED_ON);
      Serial.print("Note (Hz): ");
      Serial.println(NOTES[key]);
    }
  }
  delay(READ_MS);
}
