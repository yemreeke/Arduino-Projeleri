// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 LED Control with Push Button (Push)
// ─────────────────────────────────────────
// The LED stays on while the button is held down and turns off when it is
// released. The button pin uses the internal pull-up (INPUT_PULLUP), so no
// external resistor is needed.
//
// Pins:
//   GPIO 5 -> Red LED (with a 220 ohm resistor)
//   GPIO 4 -> Button (other leg to GND)

const int LED_PIN = 5;      // LED output
const int BUTTON_PIN = 4;   // Button input

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // Reads HIGH when not pressed
}

void loop() {
  // A pressed button pulls the pin to GND: LOW = pressed
  if (digitalRead(BUTTON_PIN) == LOW) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }
}
