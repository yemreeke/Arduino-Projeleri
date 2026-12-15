// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Pomodoro Light with the Deneyap Kart: 25 Minutes of Work, 5 Minutes of Break
// ─────────────────────────────────────────
// The Pomodoro technique for studying: press the button briefly and a 25
// minute work session starts with the LED red. When it ends, a 5 minute
// break starts and the LED blinks green. After the break a new work
// session starts by itself. Press the button again to stop the timer. Time
// is counted with millis. The Serial Monitor (115200) shows the minutes
// left and the number of finished pomodoros.
//
// Pins:
//   D15 (GPKEY) -> Onboard button, LOW when pressed
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ SETTINGS ============
const unsigned long WORK_MINUTES = 25;    // Work time (minutes)
const unsigned long BREAK_MINUTES = 5;    // Break time (minutes)
const unsigned long DEBOUNCE_MS = 50;     // Debounce time (ms)

// The three states of the timer: stopped, work, break.
enum PomodoroState { STOPPED, WORK, BREAK };
PomodoroState state = STOPPED;

unsigned long phaseStartMs = 0;           // When this phase started
unsigned long lastMinutesLeft = 0;        // Last printed minutes left
int pomodoros = 0;                        // Finished work sessions
int lastReading = HIGH;                   // Last raw reading
int buttonState = HIGH;                   // Debounced state
unsigned long lastChangeMs = 0;           // When the reading last changed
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

// Lights the LED: 0 off, 1 red, 2 green. The same colour is not written twice.
void showColor(int color) {
  if (color == ledColor) return;
  ledColor = color;
  if (color == 1) setColor(64, 0, 0);     // Red
  else if (color == 2) setColor(0, 64, 0); // Green
  else setColor(0, 0, 0);
}

// Moves to a new phase and writes it to the Serial Port.
void startPhase(PomodoroState next) {
  state = next;
  phaseStartMs = millis();
  if (next == WORK) {
    lastMinutesLeft = WORK_MINUTES;
    Serial.print("Work started, minutes: ");
    Serial.println(WORK_MINUTES);
  } else {
    lastMinutesLeft = BREAK_MINUTES;
    Serial.print("Break started, minutes: ");
    Serial.println(BREAK_MINUTES);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // HIGH while not pressed
  showColor(0);                           // Start with the LED off
  Serial.println("Press the button to start");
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
      if (state == STOPPED) {
        startPhase(WORK);
      } else {
        state = STOPPED;
        Serial.println("Stopped");
      }
    }
  }

  // ============ TIMER ============
  if (state != STOPPED) {
    unsigned long phaseMs = (state == WORK ? WORK_MINUTES : BREAK_MINUTES) * 60000UL;
    unsigned long elapsed = now - phaseStartMs;
    if (elapsed >= phaseMs) {
      if (state == WORK) {
        pomodoros++;
        Serial.print("Pomodoro done, total: ");
        Serial.println(pomodoros);
        startPhase(BREAK);
      } else {
        startPhase(WORK);
      }
    } else {
      unsigned long minutesLeft = (phaseMs - elapsed + 59999) / 60000;   // Round up
      if (minutesLeft != lastMinutesLeft) {
        lastMinutesLeft = minutesLeft;
        Serial.print("Minutes left: ");
        Serial.println(minutesLeft);
      }
    }
  }

  // ============ LED ============
  if (state == WORK) {
    showColor(1);                         // Work: steady red
  } else if (state == BREAK) {
    showColor((now - phaseStartMs) % 2000 < 1000 ? 2 : 0);   // Break: blinks green
  } else {
    showColor(0);
  }
}
