// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Toggle an LED with a Button (On/Off)
// ─────────────────────────────────────────
// Each button press toggles the LED once (on/off). The code only catches
// the moment of the press (LOW -> HIGH); holding the button does not make
// the LED blink. The 50 ms wait ignores button bounce.
//
// Pins:
//   D13 -> Button, other leg to 5V
//   D13 -> 10k resistor to GND (pull-down)
//   D7  -> LED (with a 330 ohm resistor)

int ledState = 0;     // LED state: 0 = off, 1 = on
int lastButton = 0;   // Previous button reading

void setup() {
  pinMode(13, INPUT);   // Button input (external pull-down)
  pinMode(7, OUTPUT);   // LED output
}

void loop() {
  int button = digitalRead(13);   // Read the button
  if (button != lastButton) {     // Button state changed
    if (button == 1) {            // Only at the press (LOW -> HIGH)
      ledState = !ledState;       // Flip the state
      digitalWrite(7, ledState);
    }
    delay(50);                    // Short wait to skip the bounce
    lastButton = button;          // Store this reading
  }
}
