// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   LED Chaser
// ─────────────────────────────────────────
// The 6 LEDs light up one after another for 150 ms each, so the light
// walks along the row. Shows multi-pin control with an array and a for
// loop.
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
  // Light each LED in turn for 150 ms
  for(int i = 0; i < 6; i++) {
    digitalWrite(ledPins[i], HIGH);
    delay(150);
    digitalWrite(ledPins[i], LOW);
  }
}
