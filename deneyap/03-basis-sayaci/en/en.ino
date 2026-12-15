// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Press Counter with the Deneyap Kart: Onboard Button and a Colour-Changing RGB LED
// ─────────────────────────────────────────
// Every press of the button on the board adds one to the count and the RGB
// LED moves to the next colour (red, green, blue, yellow, cyan, magenta).
// Button bounce is filtered out by waiting 50 ms, so one press always
// counts once. No extra parts are needed. The Serial Monitor (115200)
// shows the press count.
//
// Pins:
//   D15 (GPKEY) -> Onboard button, LOW when pressed
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ SETTINGS ============
const unsigned long DEBOUNCE_MS = 50;     // Debounce time (ms)
const int COLOR_COUNT = 6;                // Number of colours

// The colours that come in turn with each press (red, green, blue, yellow, cyan, magenta), at most
// 64.
const uint8_t COLORS[COLOR_COUNT][3] = {
  {64, 0, 0}, {0, 64, 0}, {0, 0, 64}, {64, 64, 0}, {0, 64, 64}, {64, 0, 64}
};

int pressCount = 0;                       // Press count
int lastReading = HIGH;                   // Last raw reading
int buttonState = HIGH;                   // Debounced state
unsigned long lastChangeMs = 0;           // When the raw reading last changed

// Writes a colour to the board's LED. Boards with an addressable LED (like the 1A v2) use
// rgbLedWrite, boards with a three-leg RGB LED (Deneyap Kart, Mini) use a separate analogWrite for
// each leg. On the first Deneyap Kart the LED is common anode and lights with LOW, so the values
// are flipped (255 minus).
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#ifdef RGB_BUILTIN
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  analogWrite(LEDR, 255 - red);
  analogWrite(LEDG, 255 - green);
  analogWrite(LEDB, 255 - blue);
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // HIGH while not pressed
  setColor(0, 0, 0);                      // Start with the LED off
  Serial.println("Press the button");
}

void loop() {
  int reading = digitalRead(PIN_BUTTON);
  if (reading != lastReading) {           // Reading changed, restart the timer
    lastChangeMs = millis();
    lastReading = reading;
  }

  // If the reading stayed the same for DEBOUNCE_MS, it is a real change.
  if (millis() - lastChangeMs >= DEBOUNCE_MS && reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {             // LOW = pressed
      pressCount++;
      int index = (pressCount - 1) % COLOR_COUNT;
      setColor(COLORS[index][0], COLORS[index][1], COLORS[index][2]);
      Serial.print("Press: ");
      Serial.println(pressCount);
    }
  }
}
