// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Drive Forward and Stop: First Move with the Motors
// ─────────────────────────────────────────
// Press the button on the mBot's board: the robot waits one second, drives
// straight forward for two seconds and stops. Every press repeats the
// move. No extra parts are needed.
//
// Pins:
//   M1 (D6, D7) -> Left motor
//   M2 (D5, D4) -> Right motor
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Onboard button

// ============ SETTINGS ============
const int SPEED = 150;                    // Motor speed, 0-255
const unsigned long DRIVE_MS = 2000;      // Time to drive forward (ms)
const unsigned long START_DELAY_MS = 1000; // Wait after the button (ms)
const int PRESS_LIMIT = 100;              // Below this value means pressed
const unsigned long POLL_MS = 20;         // How often the button is checked (ms)

MeDCMotor motorLeft(M1);                  // Left motor
MeDCMotor motorRight(M2);                 // Right motor

// Returns true while the button is down. The button pulls A7 to GND, so the reading is small while
// pressed.
bool isPressed() {
  return analogRead(PIN_BUTTON) < PRESS_LIMIT;
}

// Drives the robot straight forward. The motors are mounted mirrored, so the left motor gets a
// negative speed and the right motor a positive one.
void forward(int speed) {
  motorLeft.run(-speed);
  motorRight.run(speed);
}

// Stops both motors.
void stopMotors() {
  motorLeft.stop();
  motorRight.stop();
}

void setup() {
  stopMotors();                           // Start with the motors stopped
}

void loop() {
  // Do nothing until the button is pressed; look again a little later.
  if (!isPressed()) {
    delay(POLL_MS);
    return;
  }
  delay(START_DELAY_MS);                  // Time to move your hand away
  forward(SPEED);
  delay(DRIVE_MS);
  stopMotors();
}
