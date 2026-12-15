// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Change Colors with the mBot Button: A New Color on Every Press
// ─────────────────────────────────────────
// Every press of the button on the mBot's board moves the two RGB LEDs to
// the next color: red, green, blue, yellow, purple, cyan, white and off.
// Holding the button does not change the color again; one press is one
// step. No extra parts are needed.
//
// Pins:
//   D13 (PORT_7) -> 2 onboard RGB LEDs
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Number of LEDs on the board
const uint8_t ALL_LEDS = 0;               // Number 0 picks both LEDs
const uint8_t PIN_BUTTON = A7;            // Onboard button

// ============ SETTINGS ============
const uint8_t LEVEL = 60;                 // Brightness, 0-255
const int PRESS_LIMIT = 100;              // Below this value means pressed
const unsigned long DEBOUNCE_MS = 30;     // Wait for button bounce (ms)

// The color table: one color per row. The three numbers say whether red, green and blue are on (1
// on, 0 off).
const uint8_t COLORS[][3] = {
  {1, 0, 0},                              // Red
  {0, 1, 0},                              // Green
  {0, 0, 1},                              // Blue
  {1, 1, 0},                              // Yellow
  {1, 0, 1},                              // Purple
  {0, 1, 1},                              // Cyan
  {1, 1, 1},                              // White
  {0, 0, 0},                              // Off
};
const uint8_t COLOR_COUNT = sizeof(COLORS) / sizeof(COLORS[0]);

MeRGBLed led(PORT_7, LED_COUNT);
uint8_t colorIndex = COLOR_COUNT - 1;     // Place in the table; starts at off
bool wasPressed = false;                  // Was it down at the last reading

// Returns true while the button is down. The button pulls A7 to GND, so the reading is small while
// pressed.
bool isPressed() {
  return analogRead(PIN_BUTTON) < PRESS_LIMIT;
}

// Writes the color from the table to both LEDs and shows it.
void showColor(uint8_t index) {
  led.setColor(ALL_LEDS, COLORS[index][0] * LEVEL, COLORS[index][1] * LEVEL, COLORS[index][2] * LEVEL);
  led.show();
}

void setup() {
  showColor(colorIndex);                  // Start with the LEDs off
}

void loop() {
  bool pressed = isPressed();
  // The color changes only at the moment of the press: down now, not down at the last reading.
  if (pressed && !wasPressed) {
    colorIndex = (colorIndex + 1) % COLOR_COUNT;
    showColor(colorIndex);
  }
  wasPressed = pressed;
  delay(DEBOUNCE_MS);
}
