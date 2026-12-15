// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Dancing Robot: Music, Light and Motion
// ─────────────────────────────────────────
// Press the button and the mBot does a short dance: it repeats a figure of
// eight steps twice, plays a note on every step and changes the color of
// the LEDs. The steps forward, backward, left and right are short enough
// for the robot to stay where it is. No extra parts are needed.
//
// Pins:
//   M1 (D6, D7) -> Left motor
//   M2 (D5, D4) -> Right motor
//   D13 (PORT_7) -> 2 onboard RGB LEDs
//   D8 -> Onboard buzzer
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Onboard button
const uint8_t LED_COUNT = 2;              // Number of LEDs on the board
const uint8_t ALL_LEDS = 0;               // Number 0 picks both LEDs

// ============ SETTINGS ============
const int SPEED = 120;                    // Motor speed, 0-255
const uint8_t LEVEL = 60;                 // Brightness, 0-255
const unsigned long BEAT_MS = 300;        // Length of one beat (ms)
const unsigned long GAP_MS = 80;          // Stop between moves (ms)
const uint8_t REPEATS = 2;                // How many times it repeats
const unsigned long START_DELAY_MS = 1000; // Wait after the button (ms)
const int PRESS_LIMIT = 100;              // Below this value means pressed
const unsigned long POLL_MS = 20;         // How often the button is checked (ms)

// The dance: the move and the note (Hz) of every step. F forward, B backward, L left, R right. Both
// lists must have the same number of steps.
const char MOVES[] = {'F', 'B', 'L', 'R', 'L', 'R', 'F', 'B'};
const uint16_t NOTES[] = {262, 330, 392, 330, 392, 440, 392, 262};
const uint8_t STEP_COUNT = sizeof(MOVES) / sizeof(MOVES[0]);

MeDCMotor motorLeft(M1);                  // Left motor
MeDCMotor motorRight(M2);                 // Right motor
MeRGBLed led(PORT_7, LED_COUNT);
MeBuzzer buzzer;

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

// Starts the motors for the letter of the step.
void startMove(char move) {
  if (move == 'F') {
    forward(SPEED);
  } else if (move == 'B') {
    backward(SPEED);
  } else if (move == 'L') {
    turnLeft(SPEED);
  } else {
    turnRight(SPEED);
  }
}

// Changes the LED color by step number: red, green, blue, then red again.
void showStepColor(uint8_t step) {
  uint8_t color = step % 3;
  led.setColor(ALL_LEDS, color == 0 ? LEVEL : 0, color == 1 ? LEVEL : 0, color == 2 ? LEVEL : 0);
  led.show();
}

void setup() {
  stopMotors();                           // Start with the motors stopped
  led.setColor(ALL_LEDS, 0, 0, 0);        // Turn off
  led.show();
}

void loop() {
  // Do nothing until the button is pressed; look again a little later.
  if (!isPressed()) {
    delay(POLL_MS);
    return;
  }
  delay(START_DELAY_MS);                  // Time to move your hand away
  for (uint8_t repeat = 0; repeat < REPEATS; repeat++) {
    for (uint8_t i = 0; i < STEP_COUNT; i++) {
      showStepColor(i);
      startMove(MOVES[i]);
      buzzer.tone(NOTES[i], BEAT_MS);
      stopMotors();
      delay(GAP_MS);
    }
  }
  led.setColor(ALL_LEDS, 0, 0, 0);        // Turn off
  led.show();
}
