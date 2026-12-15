// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Police Light with the Deneyap Kart: Red and Blue Flashing RGB LED with Button Speed Control
// ─────────────────────────────────────────
// The RGB LED on the board flashes red twice and blue twice like a police
// car, without stopping. Every press of the button on the board makes it
// faster: slow, medium, fast, then slow again. No extra parts are needed.
// The Serial Monitor (115200) shows the selected speed.
//
// Pins:
//   D15 (GPKEY) -> Onboard button, LOW when pressed
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ SETTINGS ============
const unsigned long DEBOUNCE_MS = 50;     // Debounce time (ms)
const int SPEED_COUNT = 3;                // Number of speeds
const unsigned long STEP_MS[SPEED_COUNT] = {120, 80, 50};   // Step time: slow, medium, fast
const int PATTERN_LENGTH = 8;             // Steps in the pattern

// Flash pattern: 1 red, 2 blue, 0 off. Two red flashes, two blue flashes.
const uint8_t PATTERN[PATTERN_LENGTH] = {1, 0, 1, 0, 2, 0, 2, 0};

int speedIndex = 0;                       // Selected speed (0-2)
int step = 0;                             // Position in the pattern
unsigned long lastStepMs = 0;             // Time of the last step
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

// Returns true once at the moment the button is pressed. A reading that stays the same for
// DEBOUNCE_MS is a real change; only the step from HIGH to LOW counts as a press.
bool buttonPressed() {
  int reading = digitalRead(PIN_BUTTON);
  if (reading != lastReading) {           // Reading changed, restart the timer
    lastChangeMs = millis();
    lastReading = reading;
  }
  if (millis() - lastChangeMs >= DEBOUNCE_MS && reading != buttonState) {
    buttonState = reading;
    return buttonState == LOW;
  }
  return false;
}

// Shows the current step of the pattern on the LED.
void showStep() {
  if (PATTERN[step] == 1) {
    setColor(64, 0, 0);                   // Red
  } else if (PATTERN[step] == 2) {
    setColor(0, 0, 64);                   // Blue
  } else {
    setColor(0, 0, 0);                    // Off
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // HIGH while not pressed
  showStep();
  lastStepMs = millis();
  Serial.print("Speed: ");
  Serial.println(speedIndex + 1);
}

void loop() {
  // When the step time is up, move one step in the pattern. No delay, the button is read all the
  // time.
  if (millis() - lastStepMs >= STEP_MS[speedIndex]) {
    lastStepMs += STEP_MS[speedIndex];
    step = (step + 1) % PATTERN_LENGTH;
    showStep();
  }

  if (buttonPressed()) {
    speedIndex = (speedIndex + 1) % SPEED_COUNT;
    Serial.print("Speed: ");
    Serial.println(speedIndex + 1);
  }
}
