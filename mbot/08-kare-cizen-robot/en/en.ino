// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Square Drawing Robot: Four Sides with a Loop
// ─────────────────────────────────────────
// Press the button on the mBot's board and the robot draws a square on the
// floor: it drives along one side, makes a quarter turn to the right on
// the spot and repeats this four times. It ends where it started. No extra
// parts are needed.
//
// Pins:
//   M1 (D6, D7) -> Left motor
//   M2 (D5, D4) -> Right motor
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Onboard button

// ============ SETTINGS ============
const uint8_t SIDES = 4;                  // Number of sides
const int SPEED = 150;                    // Straight driving speed, 0-255
const int TURN_SPEED = 100;               // Turning speed, 0-255
const unsigned long SIDE_MS = 1500;       // Time to drive one side (ms)
const unsigned long TURN_MS = 455;        // Quarter turn time (ms)
const unsigned long PAUSE_MS = 300;       // Stop between moves (ms)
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

// Turns the robot right on the spot: the left wheel goes forward, the right wheel backward.
void turnRight(int speed) {
  motorLeft.run(-speed);
  motorRight.run(-speed);
}

// Stops both motors.
void stopMotors() {
  motorLeft.stop();
  motorRight.stop();
}

// Stops the motors and waits a short while.
void pauseRobot() {
  stopMotors();
  delay(PAUSE_MS);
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
  // The square: for every side drive straight first, then turn right.
  for (uint8_t side = 0; side < SIDES; side++) {
    forward(SPEED);
    delay(SIDE_MS);
    pauseRobot();
    turnRight(TURN_SPEED);
    delay(TURN_MS);
    pauseRobot();
  }
}
