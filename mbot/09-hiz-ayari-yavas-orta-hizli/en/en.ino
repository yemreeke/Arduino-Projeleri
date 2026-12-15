// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Speed Levels: Slow, Medium, Fast
// ─────────────────────────────────────────
// Press the button on the mBot's board and the robot drives forward and
// back at three speeds: slow first, then medium, then fast. The time is
// always the same; the higher the speed, the farther the robot goes. No
// extra parts are needed.
//
// Pins:
//   M1 (D6, D7) -> Left motor
//   M2 (D5, D4) -> Right motor
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Onboard button

// ============ SETTINGS ============
const unsigned long RUN_MS = 1000;        // Time to drive each way (ms)
const unsigned long PAUSE_MS = 500;       // Stop between moves (ms)
const unsigned long START_DELAY_MS = 1000; // Wait after the button (ms)
const int PRESS_LIMIT = 100;              // Below this value means pressed
const unsigned long POLL_MS = 20;         // How often the button is checked (ms)

// The speed table (0-255): slow, medium, fast.
const int SPEEDS[] = {100, 170, 255};
const uint8_t SPEED_COUNT = sizeof(SPEEDS) / sizeof(SPEEDS[0]);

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
  // Drive forward and come back for the same time at every speed in the table.
  for (uint8_t i = 0; i < SPEED_COUNT; i++) {
    forward(SPEEDS[i]);
    delay(RUN_MS);
    pauseRobot();
    backward(SPEEDS[i]);
    delay(RUN_MS);
    pauseRobot();
  }
}
