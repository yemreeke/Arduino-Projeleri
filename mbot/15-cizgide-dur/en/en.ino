// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Stop at the Line: Brake When It Sees Black Tape
// ─────────────────────────────────────────
// Press the button and the mBot drives straight ahead, then stops as soon
// as the line sensor underneath sees a black line. Without a line it stops
// by itself after five seconds.
//
// Pins:
//   M1 (D6, D7) -> Left motor
//   M2 (D5, D4) -> Right motor
//   PORT_2 (D9, D10) -> Line follower sensor
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Onboard button

// ============ SETTINGS ============
const int SPEED = 100;                    // Motor speed, 0-255
const unsigned long MAX_DRIVE_MS = 5000;  // Longest drive without a line (ms)
const unsigned long LINE_READ_MS = 5;     // How often the line is checked (ms)
const unsigned long START_DELAY_MS = 1000; // Wait after the button (ms)
const int PRESS_LIMIT = 100;              // Below this value means pressed
const unsigned long POLL_MS = 20;         // How often the button is checked (ms)

MeDCMotor motorLeft(M1);                  // Left motor
MeDCMotor motorRight(M2);                 // Right motor
MeLineFollower lineFollower(PORT_2);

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

// Returns true when at least one of the two sensors sees the black line. A sensor reads 0 on black
// and 1 on white.
bool onLine() {
  return lineFollower.readSensors() != S1_OUT_S2_OUT;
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
  unsigned long startTime = millis();
  // Keep driving until the line is seen or the time runs out.
  while (!onLine() && millis() - startTime < MAX_DRIVE_MS) {
    delay(LINE_READ_MS);
  }
  stopMotors();
}
