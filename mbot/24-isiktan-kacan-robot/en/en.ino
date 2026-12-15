// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Light Avoiding Robot: The Night Owl
// ─────────────────────────────────────────
// A night owl robot: press the button and the mBot waits in the dark. When
// a flashlight is held in front of it and the light rises, it turns around
// and runs away until the light drops, then stops, turns back toward the
// light and waits again. No extra parts are needed; try it in a dark room
// with a flashlight.
//
// Pins:
//   M1 (D6, D7) -> Left motor
//   M2 (D5, D4) -> Right motor
//   A6 (PORT_6) -> Onboard light sensor
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Onboard button

// ============ SETTINGS ============
const int BRIGHT = 450;                   // Brighter than this: run away
const int DARK = 300;                     // Darker than this: safe, stop
const int TURN_SPEED = 120;               // Turning speed, 0-255
const unsigned long HALF_TURN_MS = 760;   // Half turn time (ms)
const int DRIVE_SPEED = 150;              // Straight driving speed, 0-255
const unsigned long MAX_RUN_MS = 4000;    // Longest run (ms)
const unsigned long READ_MS = 50;         // Time between readings (ms)
const unsigned long START_DELAY_MS = 1000; // Wait after the button (ms)
const int PRESS_LIMIT = 100;              // Below this value means pressed
const unsigned long POLL_MS = 20;         // How often the button is checked (ms)

MeDCMotor motorLeft(M1);                  // Left motor
MeDCMotor motorRight(M2);                 // Right motor
MeLightSensor lightSensor(PORT_6);
bool running = false;                     // Is the robot on watch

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

// Turns the robot half a turn to the right on the spot and stops it: the front faces backward.
void turnAround() {
  motorLeft.run(-TURN_SPEED);
  motorRight.run(-TURN_SPEED);
  delay(HALF_TURN_MS);
  stopMotors();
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
  // If the light goes above BRIGHT, turn around and run. The run ends when the light drops below
  // DARK or the time runs out. Two separate limits stop the robot from going back and forth around
  // a single value.
  if (lightSensor.read() > BRIGHT) {
    turnAround();
    forward(DRIVE_SPEED);
    unsigned long start = millis();
    while (lightSensor.read() > DARK && millis() - start < MAX_RUN_MS) {
      delay(READ_MS);
    }
    stopMotors();
    turnAround();                         // Face the light again
  }
  delay(READ_MS);
}
