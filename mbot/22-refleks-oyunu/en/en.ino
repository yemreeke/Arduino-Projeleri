// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Reflex Game: Press the Button When the Light Comes On
// ─────────────────────────────────────────
// A reflex game: press the button, the LEDs go dark and after a random
// time they light up white. When you see the light, press the button as
// fast as you can. Your reaction time in milliseconds is printed to the
// Serial Monitor and the LEDs turn green, yellow or red depending on your
// speed. If you press before the light, the LEDs turn red and the buzzer
// makes a low sound. No extra parts are needed.
//
// Pins:
//   D13 (PORT_7) -> 2 onboard RGB LEDs
//   D8 -> Onboard buzzer
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Onboard button
const uint8_t PIN_LIGHT = A6;             // Onboard light sensor
const uint8_t LED_COUNT = 2;              // Number of LEDs on the board
const uint8_t ALL_LEDS = 0;               // Number 0 picks both LEDs

// ============ SETTINGS ============
const unsigned long MIN_WAIT_MS = 1500;   // Shortest wait before the light (ms)
const unsigned long MAX_WAIT_MS = 4000;   // Longest wait before the light (ms)
const unsigned long FAST_MS = 300;        // Faster than this is green (ms)
const unsigned long GOOD_MS = 500;        // Faster than this is yellow (ms)
const unsigned long RESULT_MS = 1500;     // How long the result stays (ms)
const uint16_t GO_HZ = 1568;              // Beep when the light comes on (Hz)
const unsigned long GO_MS = 40;           // Length of one beep (ms)
const uint16_t EARLY_HZ = 220;            // Sound for an early press (Hz)
const unsigned long EARLY_MS = 500;       // Length of the early press sound (ms)
const uint8_t LEVEL = 60;                 // Brightness, 0-255
const int PRESS_LIMIT = 100;              // Below this value means pressed

MeRGBLed led(PORT_7, LED_COUNT);
MeBuzzer buzzer;

// Returns true while the button is down. The button pulls A7 to GND, so the reading is small while
// pressed.
bool isPressed() {
  return analogRead(PIN_BUTTON) < PRESS_LIMIT;
}

// Paints both LEDs the same color and shows it.
void showAll(uint8_t r, uint8_t g, uint8_t b) {
  led.setColor(ALL_LEDS, r, g, b);
  led.show();
}

// Waits until the button is released.
void waitForRelease() {
  while (isPressed()) {
    delay(1);
  }
}

void setup() {
  Serial.begin(9600);
  // The light sensor reading is a little different at every power on; it is used as the seed so
  // that the random numbers change from game to game.
  randomSeed(analogRead(PIN_LIGHT));
}

void loop() {
  // Ready: the LEDs glow blue. Press the button to start a round.
  showAll(0, 0, LEVEL);
  while (!isPressed()) {
    delay(1);
  }
  waitForRelease();
  showAll(0, 0, 0);

  // A random wait. Pressing the button now is an early press.
  unsigned long waitMs = random(MIN_WAIT_MS, MAX_WAIT_MS);
  unsigned long start = millis();
  while (millis() - start < waitMs) {
    if (isPressed()) {
      showAll(LEVEL, 0, 0);
      buzzer.tone(EARLY_HZ, EARLY_MS);
      waitForRelease();
      delay(RESULT_MS);
      return;
    }
    delay(1);
  }

  // Light! The time is counted from the moment the LEDs come on.
  showAll(LEVEL, LEVEL, LEVEL);
  unsigned long shownAt = millis();
  buzzer.tone(GO_HZ, GO_MS);
  while (!isPressed()) {
    delay(1);
  }
  unsigned long reaction = millis() - shownAt;
  Serial.println(reaction);

  // The result color: fast is green, medium yellow, slow red.
  if (reaction < FAST_MS) {
    showAll(0, LEVEL, 0);
  } else if (reaction < GOOD_MS) {
    showAll(LEVEL, LEVEL, 0);
  } else {
    showAll(LEVEL, 0, 0);
  }
  waitForRelease();
  delay(RESULT_MS);
}
