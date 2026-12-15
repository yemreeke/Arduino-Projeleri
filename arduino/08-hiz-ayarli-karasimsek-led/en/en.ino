// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Knight Rider LED Effect with Adjustable Speed
// ─────────────────────────────────────────
// A potentiometer sets the speed of the Knight Rider (back and forth) LED
// effect. A0 is read at every step and its 0-1023 value becomes the delay
// time (ms).
//
// Pins:
//   D2, D3, D4, D5, D6, D7 -> 6 LEDs (in order)
//   Each LED with a 330 ohm resistor
//   A0 -> Potentiometer wiper
//   (outer legs to 5V and GND)

int ledPins[] = {2, 3, 4, 5, 6, 7};   // LED pins in lighting order
int potValue;                         // Pot value = delay (ms)

void setup() {
  // Set all LED pins as outputs
  for(int i = 0; i < 6; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
}

void loop() {
  // Forward: D2 to D7
  for(int i = 0; i < 6; i++) {
    potValue = analogRead(A0);        // Read the speed (0-1023)
    digitalWrite(ledPins[i], HIGH);
    delay(potValue);                  // Wait as many ms as the pot value
    digitalWrite(ledPins[i], LOW);
  }

  // Backward: D6 to D3. The end LEDs are skipped so the bounce looks seamless
  for(int i = 4; i > 0; i--) {
    potValue = analogRead(A0);
    digitalWrite(ledPins[i], HIGH);
    delay(potValue);
    digitalWrite(ledPins[i], LOW);
  }
}
