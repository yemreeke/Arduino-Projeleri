// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Single-LED Traffic Light with the Deneyap Kart: a Pedestrian Button and a State Machine
// ─────────────────────────────────────────
// The single RGB LED on the board works like a traffic light: green,
// yellow and red. Pressing the button on the board is a pedestrian
// request: green is cut short, red stays on longer and the pedestrians
// cross. No extra parts are needed. The Serial Monitor (115200) shows each
// colour and the pedestrian request.
//
// Pins:
//   D15 (GPKEY) -> Onboard button, LOW when pressed
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ SETTINGS ============
const unsigned long DEBOUNCE_MS = 50;     // Debounce time (ms)
const unsigned long GREEN_MS = 6000;      // Green time (ms)
const unsigned long MIN_GREEN_MS = 2000;  // Shortest green after a request (ms)
const unsigned long YELLOW_MS = 2000;     // Yellow time (ms)
const unsigned long RED_MS = 5000;        // Red time (ms)
const unsigned long WALK_MS = 8000;       // Red while pedestrians cross (ms)

// The three states of the light.
enum LightState { LIGHT_GREEN, LIGHT_YELLOW, LIGHT_RED };

LightState light = LIGHT_GREEN;
unsigned long stateStartMs = 0;           // When the state started
unsigned long redMs = RED_MS;             // Length of this red
bool walkRequest = false;                 // Is a pedestrian request waiting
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

// Switches to a new state, lights its colour and writes its name to the Serial port.
void setLight(LightState next) {
  light = next;
  stateStartMs = millis();
  if (light == LIGHT_GREEN) {
    setColor(0, 64, 0);
    Serial.println("Green");
  } else if (light == LIGHT_YELLOW) {
    setColor(64, 40, 0);
    Serial.println("Yellow");
  } else {
    setColor(64, 0, 0);
    Serial.println("Red");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // HIGH while not pressed
  setLight(LIGHT_GREEN);
}

void loop() {
  if (buttonPressed() && !walkRequest) {
    walkRequest = true;
    Serial.println("Pedestrian request received");
  }

  unsigned long elapsed = millis() - stateStartMs;
  if (light == LIGHT_GREEN) {
    // With a request, green stays at least MIN_GREEN_MS, then turns yellow.
    if (elapsed >= GREEN_MS || (walkRequest && elapsed >= MIN_GREEN_MS)) {
      setLight(LIGHT_YELLOW);
    }
  } else if (light == LIGHT_YELLOW) {
    if (elapsed >= YELLOW_MS) {
      redMs = walkRequest ? WALK_MS : RED_MS;
      setLight(LIGHT_RED);
      if (walkRequest) {
        Serial.println("Pedestrians may cross");
        walkRequest = false;
      }
    }
  } else if (elapsed >= redMs) {
    setLight(LIGHT_GREEN);
  }
}
