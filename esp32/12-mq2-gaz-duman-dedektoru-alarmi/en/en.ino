// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 MQ-2 Gas/Smoke Detector Alarm
// ─────────────────────────────────────────
// Reads the digital threshold output (DO) of the MQ-2 module. When gas or
// smoke passes the threshold, the warning LED turns on and the passive
// buzzer plays a siren switching between 800 and 1200 Hz every 0.2 s. Set
// the threshold with the trimpot on the module (Arduino Core 3.0+).
//
// Pins:
//   GPIO 4  -> MQ-2 DO (digital threshold output)
//   GPIO 18 -> Buzzer + leg
//   GPIO 5  -> Red LED (with a 220 ohm resistor)
//   MQ-2 VCC -> MQ-2 VCC -> 5V (VIN), GND -> GND

// Pin definitions
const int MQ2_DO_PIN  = 4;    // MQ-2 D0 (digital threshold out)
const int BUZZER_PIN  = 18;   // Passive buzzer
const int LED_PIN     = 5;    // Warning LED + 220R

// Warm-up time (ms): the MQ-2 heater needs minutes to warm up. In Wokwi 2000 is enough.
const unsigned long WARMUP_MS = 60000;
bool warmedUp = false;        // Is the warm-up over

void setup() {
  pinMode(MQ2_DO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
}

void loop() {
  // Warm-up: the DO reading is ignored, the LED blinks slowly without blocking
  if (!warmedUp) {
    if (millis() < WARMUP_MS) {
      digitalWrite(LED_PIN, (millis() / 500) % 2);   // 0.5 s on, 0.5 s off
      return;
    }
    warmedUp = true;
  }

  // MQ-2 D0 is normally HIGH and goes LOW above the threshold
  int gasState = digitalRead(MQ2_DO_PIN);

  if (gasState == LOW) {
    // Alarm: the LED turns on, the buzzer plays a two-tone siren
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 800);    // Low tone
    delay(200);
    tone(BUZZER_PIN, 1200);   // High tone
    delay(200);
  } else {
    // Idle: LED and buzzer off
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
    delay(50);
  }
}
