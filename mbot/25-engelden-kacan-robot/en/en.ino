// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Obstacle Avoiding Robot: Roam Without Hitting the Walls
// ─────────────────────────────────────────
// Press the button and the mBot drives forward while the ultrasonic sensor
// measures the way ahead. When an obstacle is closer than 20 centimeters
// it turns left on the spot; once the way is clear for more than 35
// centimeters it drives forward again. No extra parts are needed; switch
// the power off to stop it.
//
// Pins:
//   M1 (D6, D7) -> Left motor
//   M2 (D5, D4) -> Right motor
//   PORT_3 (A3) -> Ultrasonic sensor
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Onboard button

// ============ SETTINGS ============
const int SPEED = 130;                    // Straight driving speed, 0-255
const int TURN_SPEED = 110;               // Turning speed, 0-255
const float SAFE_CM = 20;                 // Closer than this: turn (cm)
const float CLEAR_CM = 35;                // Farther than this: the way is clear (cm)
const unsigned long EXTRA_TURN_MS = 150;  // Turn a bit more so the body clears too (ms)
const unsigned long READ_MS = 30;         // Time between readings (ms)
const unsigned long START_DELAY_MS = 1000; // Wait after the button (ms)
const int PRESS_LIMIT = 100;              // Below this value means pressed
const unsigned long POLL_MS = 20;         // How often the button is checked (ms)

MeDCMotor motorLeft(M1);                  // Left motor
MeDCMotor motorRight(M2);                 // Right motor
MeUltrasonicSensor ultrasonic(PORT_3);
bool running = false;                     // Is the robot driving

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
  float cm = ultrasonic.distanceCm();     // Distance in centimeters
  if (cm < SAFE_CM) {
    // An obstacle is close: turn left until the way is clear. With nothing in front the sensor
    // returns 400, which also counts as a clear way.
    turnLeft(TURN_SPEED);
    while (ultrasonic.distanceCm() < CLEAR_CM) {
      delay(READ_MS);
    }
    delay(EXTRA_TURN_MS);
  }
  forward(SPEED);
  delay(READ_MS);
}
