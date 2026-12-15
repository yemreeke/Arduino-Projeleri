// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   LED Chaser with Adjustable Speed
// ─────────────────────────────────────────
// A potentiometer sets the speed of the walking LED effect. A0 is read at
// every step and its 0-1023 value becomes the delay time (ms).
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
  for(int i = 0; i < 6; i++) {
    potValue = analogRead(A0);        // Read the speed (0-1023)
    digitalWrite(ledPins[i], HIGH);
    delay(potValue);                  // Wait as many ms as the pot value
    digitalWrite(ledPins[i], LOW);
  }
}
