// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Timer: A Quarter Turn Every 10 Seconds
// ─────────────────────────────────────────
// Press the button to start the timer and the mBot makes a quarter turn to
// the right every ten seconds; in between it waits without moving. No
// extra parts are needed.
//
// Pins:
//   M1 (D6, D7) -> Left motor
//   M2 (D5, D4) -> Right motor
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Onboard button

// ============ SETTINGS ============
const unsigned long INTERVAL_MS = 10000;  // Time between two turns (ms)
const int TURN_SPEED = 100;               // Turning speed, 0-255
const unsigned long TURN_MS = 455;        // Quarter turn time (ms)
const int PRESS_LIMIT = 100;              // Below this value means pressed
const unsigned long POLL_MS = 20;         // How often the button is checked (ms)

MeDCMotor motorLeft(M1);                  // Left motor
MeDCMotor motorRight(M2);                 // Right motor
bool running = false;                     // Has the timer started
unsigned long lastTurn = 0;               // When the last turn started (ms)

// Returns true while the button is down. The button pulls A7 to GND, so the reading is small while
// pressed.
bool isPressed() {
  return analogRead(PIN_BUTTON) < PRESS_LIMIT;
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

void setup() {
  stopMotors();                           // Start with the motors stopped
}

void loop() {
  // Wait until the button is pressed; the press starts the timer.
  if (!running) {
    if (isPressed()) {
      running = true;
      lastTurn = millis();
    }
    delay(POLL_MS);
    return;
  }
  // millis gives the time since the board was switched on. When enough time has passed since the
  // last turn the robot turns again.
  if (millis() - lastTurn >= INTERVAL_MS) {
    lastTurn = millis();
    turnRight(TURN_SPEED);
    delay(TURN_MS);
    stopMotors();
  }
  delay(POLL_MS);
}
