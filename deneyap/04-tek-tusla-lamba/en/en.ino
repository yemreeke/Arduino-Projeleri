// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   One-Button Lamp with the Deneyap Kart: Toggle the LED with a Button and Edge Detection
// ─────────────────────────────────────────
// Press the button on the board once and the LED turns on; press it again
// and it turns off. Holding the button does not change anything, only the
// moment of pressing counts. Button bounce is filtered out by waiting 50
// ms. No extra parts are needed. The Serial Monitor (115200) shows when
// the lamp turns on and off.
//
// Pins:
//   D15 (GPKEY) -> Onboard button, LOW when pressed
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_BUTTON = GPKEY;
const uint8_t PIN_LED = LED_BUILTIN;

// On the first Deneyap Kart the RGB LED is common anode and lights with LOW; on the other boards
// HIGH lights it.
#ifdef ARDUINO_DYDK
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;
#else
const uint8_t LED_ON = HIGH;
const uint8_t LED_OFF = LOW;
#endif

// ============ SETTINGS ============
const unsigned long DEBOUNCE_MS = 50;     // Debounce time (ms)

bool lampOn = false;                      // Is the lamp on
int lastReading = HIGH;                   // Last raw reading
int buttonState = HIGH;                   // Debounced state
unsigned long lastChangeMs = 0;           // When the raw reading last changed

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // HIGH while not pressed
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // Start with the lamp off
}

void loop() {
  int reading = digitalRead(PIN_BUTTON);
  if (reading != lastReading) {           // Reading changed, restart the timer
    lastChangeMs = millis();
    lastReading = reading;
  }

  // If the reading stayed the same for DEBOUNCE_MS, it is a real change. Only the step from HIGH to
  // LOW, the moment of pressing, toggles the lamp.
  if (millis() - lastChangeMs >= DEBOUNCE_MS && reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {
      lampOn = !lampOn;                   // Flip the state
      digitalWrite(PIN_LED, lampOn ? LED_ON : LED_OFF);
      Serial.println(lampOn ? "Lamp on" : "Lamp off");
    }
  }
}
