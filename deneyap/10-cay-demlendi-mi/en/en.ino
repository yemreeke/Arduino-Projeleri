// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Is the Tea Ready? Deneyap Kart 15 Minute Brewing Timer with the Button and LED
// ─────────────────────────────────────────
// When you put the tea on to brew, press the board's button briefly: the
// brewing timer starts (15 minutes by default), and while the LED flashes
// orange every 2 seconds the timer is running. When time is up the LED
// blinks green, a short press stops it. Hold the button for 1 second while
// the timer runs to cancel it. The timer works with millis, without delay.
// The Serial Monitor (115200) shows the minutes left.
//
// Pins:
//   D15 (GPKEY) -> Onboard button, LOW when pressed
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ SETTINGS ============
const unsigned long BREW_MINUTES = 15;    // Brewing time (minutes)
const unsigned long LONG_PRESS_MS = 1000; // Long press, cancel (ms)
const unsigned long DEBOUNCE_MS = 50;     // Debounce time (ms)
const unsigned long BREW_MS = BREW_MINUTES * 60000UL;

// The three states of the timer: waiting, brewing, ready.
enum TeaState { WAITING, BREWING, READY };
TeaState state = WAITING;

unsigned long brewStartMs = 0;            // When brewing started
unsigned long lastMinutesLeft = 0;        // Last printed minutes left
int lastReading = HIGH;                   // Last raw reading
int buttonState = HIGH;                   // Debounced state
unsigned long lastChangeMs = 0;           // When the reading last changed
unsigned long pressStartMs = 0;           // When the press started
bool longPressDone = false;               // Was this press handled
int ledColor = -1;                        // Colour last written to the LED

// Writes a colour to the board's LED. Boards with an addressable LED use rgbLedWrite, the Mini uses
// a separate analogWrite for each leg. On the Deneyap Kart the red and green legs share the RX/TX
// pins of the Serial Port, so only the blue leg is used.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#if defined(RGB_BUILTIN)
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  // On the Deneyap Kart the LED lights with LOW (common anode)
  analogWrite(LEDB, 255 - (green > red ? green : red));
  (void)blue;
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// Lights the LED for the state: 0 off, 1 orange, 2 green. The same colour is not written twice.
void showColor(int color) {
  if (color == ledColor) return;
  ledColor = color;
  if (color == 1) setColor(64, 20, 0);    // Orange
  else if (color == 2) setColor(0, 64, 0); // Green
  else setColor(0, 0, 0);
}

void startBrewing() {
  state = BREWING;
  brewStartMs = millis();
  lastMinutesLeft = BREW_MINUTES;
  Serial.print("Brewing started, minutes: ");
  Serial.println(BREW_MINUTES);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // HIGH while not pressed
  showColor(0);                           // Start with the LED off
  Serial.println("Put the tea on and press the button");
}

void loop() {
  unsigned long now = millis();

  // ============ BUTTON ============
  int reading = digitalRead(PIN_BUTTON);
  if (reading != lastReading) {           // Reading changed
    lastChangeMs = now;
    lastReading = reading;
  }
  if (now - lastChangeMs >= DEBOUNCE_MS && reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {             // Pressed
      pressStartMs = now;
      longPressDone = false;
      if (state == READY) {               // Tea ready: stop the LED
        state = WAITING;
        longPressDone = true;             // No new brew on release
        Serial.println("Enjoy your tea");
      }
    } else if (!longPressDone && state == WAITING) {   // Short press released
      startBrewing();
    }
  }
  // If the button stays down for LONG_PRESS_MS it is a long press: brewing is cancelled.
  if (buttonState == LOW && !longPressDone && now - pressStartMs >= LONG_PRESS_MS) {
    longPressDone = true;
    if (state == BREWING) {
      state = WAITING;
      Serial.println("Cancelled");
    }
  }

  // ============ TIMER ============
  if (state == BREWING) {
    unsigned long elapsed = now - brewStartMs;
    if (elapsed >= BREW_MS) {
      state = READY;
      Serial.println("Tea is ready!");
    } else {
      unsigned long minutesLeft = (BREW_MS - elapsed + 59999) / 60000;   // Round up
      if (minutesLeft != lastMinutesLeft) {
        lastMinutesLeft = minutesLeft;
        Serial.print("Minutes left: ");
        Serial.println(minutesLeft);
      }
    }
  }

  // ============ LED ============
  if (state == BREWING) {
    // Orange for 150 ms every 2 s
    showColor((now - brewStartMs) % 2000 < 150 ? 1 : 0);
  } else if (state == READY) {
    showColor((now - brewStartMs) % 1000 < 500 ? 2 : 0);   // Blinks green
  } else {
    showColor(0);
  }
}
