// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Light Seeking Robot: Search and Drive Toward the Brightest Spot
// ─────────────────────────────────────────
// Press the button and the mBot looks for light: it turns a full circle on
// the spot in eight steps and reads the light sensor at every step. It
// turns to the brightest direction, drives forward for a while and
// searches again. When the light is very close it stops. No extra parts
// are needed; try it in a dark room with a flashlight.
//
// Pins:
//   M1 (D6, D7) -> Left motor
//   M2 (D5, D4) -> Right motor
//   A6 (PORT_6) -> Onboard light sensor
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Onboard button

// ============ SETTINGS ============
const int TURN_SPEED = 120;               // Turning speed, 0-255
const unsigned long STEP_MS = 190;        // One search step, an eighth of a turn (ms)
const uint8_t STEPS = 8;                  // Steps in one full turn
const unsigned long SETTLE_MS = 80;       // Pause before reading (ms)
const int DRIVE_SPEED = 150;              // Straight driving speed, 0-255
const unsigned long DRIVE_MS = 1000;      // One drive toward the light (ms)
const int ARRIVED = 600;                  // Brighter than this: arrived, stop
const unsigned long START_DELAY_MS = 1000; // Wait after the button (ms)
const int PRESS_LIMIT = 100;              // Below this value means pressed
const unsigned long POLL_MS = 20;         // How often the button is checked (ms)

MeDCMotor motorLeft(M1);                  // Left motor
MeDCMotor motorRight(M2);                 // Right motor
MeLightSensor lightSensor(PORT_6);
bool running = false;                     // Is the robot looking for light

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

// Turns the robot one step to the right (an eighth of a turn), stops it and waits so the light
// sensor reads calmly.
void turnStep() {
  motorLeft.run(-TURN_SPEED);
  motorRight.run(-TURN_SPEED);
  delay(STEP_MS);
  stopMotors();
  delay(SETTLE_MS);
}

void setup() {
  stopMotors();                           // Start with the motors stopped
}

void loop() {
  if (!running) {
    // Do nothing until the button is pressed; look again a little later.
    if (!isPressed()) {
      delay(POLL_MS);
      return;
    }
    delay(START_DELAY_MS);                // Time to move your hand away
    running = true;
  }
  // Search: turn a full circle in eight steps, read the light at every step and remember the
  // brightest step. The sensor sits at the front of the board, so it is closest to the light when
  // the robot faces it.
  int best = -1;
  uint8_t bestStep = 0;
  for (uint8_t i = 0; i < STEPS; i++) {
    int value = lightSensor.read();
    if (value > best) {
      best = value;
      bestStep = i;
    }
    turnStep();
  }
  // If the light is very close, stop and wait for the button.
  if (best > ARRIVED) {
    running = false;
    return;
  }
  // After the full circle the robot faces where it started; turn to the brightest step and drive
  // forward.
  for (uint8_t i = 0; i < bestStep; i++) {
    turnStep();
  }
  forward(DRIVE_SPEED);
  delay(DRIVE_MS);
  stopMotors();
}
