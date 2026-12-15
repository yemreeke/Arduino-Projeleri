// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot First Drive: Forward, Backward, Right and Left
// ─────────────────────────────────────────
// Press the button on the mBot's board and the robot does the four basic
// moves in turn: it drives forward, comes back, turns right on the spot
// and turns left. Each move is a function of its own. No extra parts are
// needed.
//
// Pins:
//   M1 (D6, D7) -> Left motor
//   M2 (D5, D4) -> Right motor
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Onboard button

// ============ SETTINGS ============
const int SPEED = 150;                    // Straight driving speed, 0-255
const int TURN_SPEED = 100;               // Turning speed, 0-255
const unsigned long MOVE_MS = 1000;       // Straight driving time (ms)
const unsigned long TURN_MS = 455;        // Quarter turn time (ms)
const unsigned long PAUSE_MS = 500;       // Stop between moves (ms)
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

// Drives the robot straight backward: both motors turn the opposite way to forward.
void backward(int speed) {
  motorLeft.run(speed);
  motorRight.run(-speed);
}

// Turns the robot right on the spot: the left wheel goes forward, the right wheel backward.
void turnRight(int speed) {
  motorLeft.run(-speed);
  motorRight.run(-speed);
}

// Turns the robot left on the spot: the right wheel goes forward, the left wheel backward.
void turnLeft(int speed) {
  motorLeft.run(speed);
  motorRight.run(speed);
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
  forward(SPEED);
  delay(MOVE_MS);
  pauseRobot();
  backward(SPEED);
  delay(MOVE_MS);
  pauseRobot();
  turnRight(TURN_SPEED);
  delay(TURN_MS);
  pauseRobot();
  turnLeft(TURN_SPEED);
  delay(TURN_MS);
  stopMotors();
}
