// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Reaction Timer with the Deneyap Kart: a Reflex Game with the Onboard Button and RGB LED
// ─────────────────────────────────────────
// The LED lights red and turns green at a random moment between 2 and 5
// seconds. Press the button on the board as soon as you see green: your
// reaction time in milliseconds goes to the Serial Monitor (115200) and
// your best time is kept. Pressing too early does not count. No extra
// parts are needed.
//
// Pins:
//   D15 (GPKEY) -> Onboard button, LOW when pressed
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ SETTINGS ============
const unsigned long MIN_WAIT_MS = 2000;   // Shortest wait (ms)
const unsigned long MAX_WAIT_MS = 5000;   // Longest wait (ms)
const unsigned long TIMEOUT_MS = 3000;    // Longest wait on green (ms)
const unsigned long RESULT_MS = 2000;     // How long the result stays (ms)
const unsigned long DEBOUNCE_MS = 50;     // Minimum time between two edges (ms)

// The three states of the game: waiting on red, waiting for the press on green, result.
enum GameState { STATE_WAIT, STATE_GO, STATE_RESULT };

GameState state = STATE_WAIT;
unsigned long stateStartMs = 0;           // When the state started
unsigned long waitMs = 0;                 // This round's random wait
unsigned long bestMs = 0;                 // Best time, 0 = none yet
int lastReading = HIGH;                   // Last accepted reading
unsigned long lastEdgeMs = 0;             // Time of the last edge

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

// Catches the moment the button is pressed (HIGH to LOW). After an edge no new edge is accepted for
// DEBOUNCE_MS, so bounce never counts as a second press, yet the first press is not delayed.
bool buttonPressed() {
  int reading = digitalRead(PIN_BUTTON);
  if (reading == lastReading || millis() - lastEdgeMs < DEBOUNCE_MS) {
    return false;
  }
  lastReading = reading;
  lastEdgeMs = millis();
  return reading == LOW;
}

// New round: the LED goes red and the wait is picked at random.
void startRound() {
  state = STATE_WAIT;
  stateStartMs = millis();
  waitMs = random(MIN_WAIT_MS, MAX_WAIT_MS + 1);
  setColor(64, 0, 0);
  Serial.println("Get ready");
}

// Lights the result colour and stays in the result state for RESULT_MS.
void showResult(uint8_t red, uint8_t green, uint8_t blue) {
  setColor(red, green, blue);
  state = STATE_RESULT;
  stateStartMs = millis();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // HIGH while not pressed
  startRound();
}

void loop() {
  bool pressed = buttonPressed();
  unsigned long elapsed = millis() - stateStartMs;

  if (state == STATE_WAIT) {
    if (pressed) {                        // Pressed before green
      Serial.println("Too early");
      showResult(64, 32, 0);              // Orange
    } else if (elapsed >= waitMs) {
      state = STATE_GO;
      stateStartMs = millis();
      setColor(0, 64, 0);                 // Green: press now
    }
  } else if (state == STATE_GO) {
    if (pressed) {
      unsigned long reactionMs = elapsed;
      Serial.print("Reaction time: ");
      Serial.print(reactionMs);
      Serial.println(" ms");
      if (bestMs == 0 || reactionMs < bestMs) {
        bestMs = reactionMs;
      }
      Serial.print("Best: ");
      Serial.print(bestMs);
      Serial.println(" ms");
      showResult(0, 0, 64);               // Blue
    } else if (elapsed >= TIMEOUT_MS) {
      Serial.println("Time is up");
      showResult(0, 0, 0);
    }
  } else if (elapsed >= RESULT_MS) {      // Result shown, new round
    startRound();
  }
}
