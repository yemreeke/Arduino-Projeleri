// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   First Program with mBot: Light Up the Onboard RGB LEDs
// ─────────────────────────────────────────
// The two RGB LEDs on the mBot's board (mCore) light up red, green and
// blue together, then the right one turns yellow, the left one purple, and
// both go off. No extra parts or wires are needed; the code is uploaded
// over the USB cable.
//
// Pins:
//   D13 (PORT_7) -> 2 onboard RGB LEDs

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Number of LEDs on the board
const uint8_t ALL_LEDS = 0;               // Number 0 picks both LEDs
const uint8_t RIGHT_LED = 1;              // Right LED
const uint8_t LEFT_LED = 2;               // Left LED

// ============ SETTINGS ============
const uint8_t LEVEL = 60;                 // Brightness, 0-255
const unsigned long COLOR_MS = 1000;      // Time for each color (ms)
const unsigned long OFF_MS = 500;         // Dark pause (ms)

MeRGBLed led(PORT_7, LED_COUNT);

// Writes the color to the chosen LED and shows it at once. The LED does not change until show() is
// called.
void showColor(uint8_t index, uint8_t red, uint8_t green, uint8_t blue) {
  led.setColor(index, red, green, blue);
  led.show();
}

void setup() {
  showColor(ALL_LEDS, 0, 0, 0);           // Start with the LEDs off
}

void loop() {
  showColor(ALL_LEDS, LEVEL, 0, 0);       // Red
  delay(COLOR_MS);
  showColor(ALL_LEDS, 0, LEVEL, 0);       // Green
  delay(COLOR_MS);
  showColor(ALL_LEDS, 0, 0, LEVEL);       // Blue
  delay(COLOR_MS);

  // The two LEDs can be colored one by one too: yellow on the right, purple on the left.
  led.setColor(RIGHT_LED, LEVEL, LEVEL, 0);
  led.setColor(LEFT_LED, LEVEL, 0, LEVEL);
  led.show();
  delay(COLOR_MS);

  showColor(ALL_LEDS, 0, 0, 0);           // Turn off
  delay(OFF_MS);
}
