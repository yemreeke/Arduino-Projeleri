// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Remote Color Picker: One Color for Each Key
// ─────────────────────────────────────────
// The number keys on the mBot's infrared remote pick the color of the two
// LEDs on the board: 1 red, 2 green, 3 blue, 4 yellow, 5 purple, 6 cyan, 7
// white; 0 turns the LEDs off. No extra parts are needed.
//
// Pins:
//   D13 (PORT_7) -> 2 onboard RGB LEDs
//   D2 -> Onboard IR receiver

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Number of LEDs on the board
const uint8_t ALL_LEDS = 0;               // Number 0 picks both LEDs

// ============ SETTINGS ============
const uint8_t LEVEL = 60;                 // Brightness, 0-255

// The remote keys and the color table: a key lights the color at the same position. The keys are 1
// to 7 and 0. The three numbers say whether red, green and blue are on (1 on, 0 off).
const uint8_t KEYS[] = {IR_BUTTON_1, IR_BUTTON_2, IR_BUTTON_3, IR_BUTTON_4,
                        IR_BUTTON_5, IR_BUTTON_6, IR_BUTTON_7, IR_BUTTON_0};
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
const uint8_t KEY_COUNT = sizeof(KEYS) / sizeof(KEYS[0]);

MeRGBLed led(PORT_7, LED_COUNT);
MeIR ir;

// Writes the color from the table to both LEDs and shows it.
void showColor(uint8_t index) {
  led.setColor(ALL_LEDS, COLORS[index][0] * LEVEL, COLORS[index][1] * LEVEL, COLORS[index][2] * LEVEL);
  led.show();
}

void setup() {
  ir.begin();                             // Start the remote receiver
  showColor(KEY_COUNT - 1);               // Start with the LEDs off
}

void loop() {
  // decode returns true when a new key has arrived from the remote; the key code is inside value.
  if (ir.decode()) {
    uint8_t code = (ir.value >> 16) & 0xff;
    for (uint8_t i = 0; i < KEY_COUNT; i++) {
      if (code == KEYS[i]) {
        showColor(i);
      }
    }
  }
}
