// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 LED Control with Pushbutton (Toggle)
// ─────────────────────────────────────────
// Each press of the button toggles the LED: on becomes off, off becomes
// on. A 50 ms debounce makes sure one press gives exactly one toggle.
//
// Pins:
//   GPIO 5 -> Red LED (with a 220 ohm resistor)
//   GPIO 4 -> Button (other leg to GND)

const int LED_PIN = 5;      // LED output
const int BUTTON_PIN = 4;   // Button input

bool ledState = false;               // Is the LED on now
bool lastButton = HIGH;              // Previous button reading
bool stableButton = HIGH;            // Stable (debounced) button state
unsigned long lastChange = 0;        // Last time the reading changed (ms)
const unsigned long DEBOUNCE = 50;   // Debounce time (ms)

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // Reads HIGH when not pressed
}

void loop() {
  bool buttonState = digitalRead(BUTTON_PIN);

  // Restart the timer whenever the reading changes
  if (buttonState != lastButton) lastChange = millis();

  // A reading that stays the same for DEBOUNCE ms counts as stable. The LED toggles once, only when
  // the stable state turns LOW (a new press).
  if (millis() - lastChange > DEBOUNCE && buttonState != stableButton) {
    stableButton = buttonState;
    if (stableButton == LOW) {
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
    }
  }
  lastButton = buttonState;
}
