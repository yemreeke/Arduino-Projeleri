// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Color Fade with mBot: A Rainbow on the RGB LEDs
// ─────────────────────────────────────────
// The two RGB LEDs on the mBot's board fade smoothly through the colors of
// the rainbow: from red to green, green to blue and blue back to red. The
// left LED runs a little ahead of the right one on the color wheel, so the
// two always show different shades. No extra parts.
//
// Pins:
//   D13 (PORT_7) -> 2 onboard RGB LEDs

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Number of LEDs on the board
const uint8_t RIGHT_LED = 1;              // Right LED
const uint8_t LEFT_LED = 2;               // Left LED

// ============ SETTINGS ============
const uint8_t LEVEL = 60;                 // Brightness, 0-255
const unsigned long STEP_MS = 20;         // Wait between two steps (ms)
const uint8_t LEFT_OFFSET = 64;           // Lead of the left LED on the wheel

MeRGBLed led(PORT_7, LED_COUNT);
uint8_t wheelPos = 0;                     // Place on the color wheel, 0-255

// Turns a number from 0 to 85 into a brightness from 0 to LEVEL.
uint8_t scale(uint8_t part) {
  return (uint16_t)part * LEVEL / 85;
}

// The color wheel: 0 is red, 85 green, 170 blue and 255 red again. In between, one color falls
// while the next one rises.
void setWheelColor(uint8_t index, uint8_t pos) {
  if (pos < 85) {
    led.setColor(index, LEVEL - scale(pos), scale(pos), 0);
  } else if (pos < 170) {
    pos -= 85;
    led.setColor(index, 0, LEVEL - scale(pos), scale(pos));
  } else {
    pos -= 170;
    led.setColor(index, scale(pos), 0, LEVEL - scale(pos));
  }
}

void setup() {
  led.setColor(0, 0, 0);                  // Start with the LEDs off
  led.show();
}

void loop() {
  setWheelColor(RIGHT_LED, wheelPos);
  setWheelColor(LEFT_LED, (uint8_t)(wheelPos + LEFT_OFFSET));
  led.show();
  wheelPos++;                             // Wraps back to 0 after 255
  delay(STEP_MS);
}
