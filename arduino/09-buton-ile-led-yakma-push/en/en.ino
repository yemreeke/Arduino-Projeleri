// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   LED Control with a Push Button (Push)
// ─────────────────────────────────────────
// The LED stays on while the button is held and turns off when it is
// released (push). Shows reading a button with digitalRead and if-else.
//
// Pins:
//   D13 -> Button, other leg to 5V
//   D13 -> 10k resistor to GND (pull-down)
//   D7  -> LED (with a 330 ohm resistor)

void setup() {
  pinMode(13, INPUT);    // Button input (external pull-down)
  pinMode(7, OUTPUT);    // LED output
}

void loop() {
  if (digitalRead(13) == HIGH) {   // Is the button pressed?
    digitalWrite(7, HIGH);         // Pressed: LED on
  } else {
    digitalWrite(7, LOW);          // Released: LED off
  }
}
