// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Holiday Light Show with the Deneyap Kart: Three Red and White RGB LED Effects at the Press of a Button
// ─────────────────────────────────────────
// The RGB LED on the board puts on a light show in the colours of the
// flag, red and white. There are three effects: a soft wave from red to
// white, red and white taking turns, and white sparkles on red. Each press
// of the button on the board moves to the next effect. No extra parts are
// needed. The Serial Monitor (115200) shows the name of the effect.
//
// Pins:
//   D15 (GPKEY) -> Onboard button, LOW when pressed
//   D9 (RGBLED) -> Onboard RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ SETTINGS ============
const unsigned long DEBOUNCE_MS = 50;     // Debounce time (ms)
const int BRIGHTNESS = 64;                // Maximum brightness (0-255)
const unsigned long WAVE_MS = 3000;       // One round of the wave (ms)
const unsigned long SWAP_MS = 500;        // One colour while taking turns (ms)
const unsigned long SPARKLE_MS = 2000;    // One round of sparkles (ms)
const unsigned long FLASH_MS = 80;        // One sparkle (ms)
const int EFFECT_COUNT = 3;               // Number of effects

const char *EFFECT_NAMES[EFFECT_COUNT] = {
  "Wave", "Taking turns", "Sparkle"
};

int effect = 0;                           // Selected effect
unsigned long effectStartMs = 0;          // When the effect started
uint8_t shownRed = 255;                   // Last colour on the LED
uint8_t shownGreen = 255;
uint8_t shownBlue = 255;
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

// Writes to the LED only when the colour changed; does not send the same colour again and again.
void showColor(uint8_t red, uint8_t green, uint8_t blue) {
  if (red != shownRed || green != shownGreen || blue != shownBlue) {
    setColor(red, green, blue);
    shownRed = red;
    shownGreen = green;
    shownBlue = blue;
  }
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

// Works out the colour of the selected effect at t milliseconds and shows it.
void showEffect(unsigned long t) {
  if (effect == 0) {
    // Wave: green and blue rise together from 0 to BRIGHTNESS and fall, red stays on: red -> white
    // -> red.
    unsigned long p = t % WAVE_MS;
    unsigned long half = WAVE_MS / 2;
    uint8_t level = p < half ? p * BRIGHTNESS / half : (WAVE_MS - p) * BRIGHTNESS / half;
    showColor(BRIGHTNESS, level, level);
  } else if (effect == 1) {
    if ((t / SWAP_MS) % 2 == 0) {
      showColor(BRIGHTNESS, 0, 0);        // Red
    } else {
      showColor(BRIGHTNESS, BRIGHTNESS, BRIGHTNESS);   // White
    }
  } else {
    // Sparkle: two short white flashes on red at the start of each round.
    unsigned long p = t % SPARKLE_MS;
    if (p < FLASH_MS || (p >= 3 * FLASH_MS && p < 4 * FLASH_MS)) {
      showColor(BRIGHTNESS, BRIGHTNESS, BRIGHTNESS);
    } else {
      showColor(BRIGHTNESS, 0, 0);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // HIGH while not pressed
  effectStartMs = millis();
  Serial.println(EFFECT_NAMES[effect]);
}

void loop() {
  if (buttonPressed()) {
    effect = (effect + 1) % EFFECT_COUNT;
    effectStartMs = millis();
    Serial.println(EFFECT_NAMES[effect]);
  }
  showEffect(millis() - effectStartMs);
}
