// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   3x4 Keypad Operation
// ─────────────────────────────────────────
// The key pressed on the 3x4 keypad is read and printed to the Serial
// Monitor (9600 baud). The Keypad library scans the rows and columns.
//
// Pins:
//   D8, D7, D6, D5 -> Keypad rows 1-4
//   D4, D3, D2     -> Keypad columns 1-3

#include <Keypad.h>

const byte ROWS = 4;   // Number of rows
const byte COLS = 3;   // Number of columns

// Keypad layout
char keys[ROWS][COLS] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};

byte rowPins[ROWS] = {8, 7, 6, 5};   // Row pins
byte colPins[COLS] = {4, 3, 2};      // Column pins

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(9600);
  Serial.println("Keypad Initialized...");
}

void loop() {
  // Get the pressed key, NO_KEY if none
  char pressedKey = keypad.getKey();

  if (pressedKey != NO_KEY) {
    Serial.print("Pressed Key: ");
    Serial.println(pressedKey);
  }
}
