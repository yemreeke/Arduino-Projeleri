// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Night Light with Ldr
// ─────────────────────────────────────────
// Turns the LED on automatically when it gets dark. The LDR voltage
// divider is read on A0; when the value drops below 50 (dark) the LED on
// D13 turns on, and it turns off in the light.
//
// Pins:
//   D13 -> LED (with a 330 ohm resistor)
//   A0 -> Junction of the LDR and the 10k resistor
//   LDR other leg to 5V, 10k other leg to GND

int value;   // Light reading (0-1023)

void setup() {
  pinMode(13, OUTPUT);   // LED output
}

void loop() {
  value = analogRead(A0);   // Read the light level

  // Threshold 50: anything below counts as dark. Tune the sensitivity with this number
  if (value < 50) {
    digitalWrite(13, HIGH);   // Dark: LED on
  } else {
    digitalWrite(13, LOW);    // Bright: LED off
  }
}
