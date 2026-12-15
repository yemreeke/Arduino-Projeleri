// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 Knight Rider LED
// ─────────────────────────────────────────
// The 6 LEDs light up one by one from left to right, then back from right
// to left (Knight Rider effect). Shows arrays and two-way for loops.
//
// Pins:
//   GPIO 5, 18, 19, 21, 22, 23 -> 6 LEDs (in order)
//   Each LED with a 330 ohm resistor, cathodes to GND

const int LED_PINS[] = {5, 18, 19, 21, 22, 23};   // LED pins, in order
const int LED_COUNT = 6;                          // Number of LEDs
const int DELAY_MS = 100;                         // On time per LED (ms)

void setup() {
  // Set all LED pins as outputs
  for (int i = 0; i < LED_COUNT; i++) {
    pinMode(LED_PINS[i], OUTPUT);
  }
}

void loop() {
  // Right
  for (int i = 0; i < LED_COUNT; i++) {
    digitalWrite(LED_PINS[i], HIGH);
    delay(DELAY_MS);
    digitalWrite(LED_PINS[i], LOW);
  }
  // Left: the end LEDs are skipped so the bounce looks seamless
  for (int i = LED_COUNT - 2; i >= 1; i--) {
    digitalWrite(LED_PINS[i], HIGH);
    delay(DELAY_MS);
    digitalWrite(LED_PINS[i], LOW);
  }
}
