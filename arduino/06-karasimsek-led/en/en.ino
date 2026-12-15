// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Knight Rider LED Effect
// ─────────────────────────────────────────
// The 6 LEDs light up one by one forward, then backward (Knight Rider
// effect). Shows bidirectional for loop logic.
//
// Pins:
//   D2, D3, D4, D5, D6, D7 -> 6 LEDs (in order)
//   Each LED with a 330 ohm resistor

int ledPins[] = {2, 3, 4, 5, 6, 7};   // LED pins in lighting order

void setup() {
  // Set all LED pins as outputs
  for(int i = 0; i < 6; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
}

void loop() {
  // Forward: D2 to D7, 100 ms per LED
  for(int i = 0; i < 6; i++) {
    digitalWrite(ledPins[i], HIGH);
    delay(100);
    digitalWrite(ledPins[i], LOW);
  }

  // Backward: D6 to D3. The end LEDs are skipped so the bounce looks seamless
  for(int i = 4; i > 0; i--) {
    digitalWrite(ledPins[i], HIGH);
    delay(100);
    digitalWrite(ledPins[i], LOW);
  }
}
