// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Police Car: Siren, Flashing Lights and a Drive
// ─────────────────────────────────────────
// Press the button and the mBot becomes a police car: it drives straight
// ahead while a two tone siren plays and the LEDs swap between red and
// blue. After three seconds it stops and goes quiet. No extra parts are
// needed.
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
const uint8_t RIGHT_LED = 1;              // Right LED
const uint8_t LEFT_LED = 2;               // Left LED

// ============ SETTINGS ============
const int SPEED = 120;                    // Motor speed, 0-255
const uint8_t LEVEL = 60;                 // Brightness, 0-255
const uint16_t SIREN_HIGH_HZ = 880;       // High siren tone (Hz)
const uint16_t SIREN_LOW_HZ = 660;        // Low siren tone (Hz)
const unsigned long STEP_MS = 300;        // Length of one note (ms)
const uint8_t CYCLES = 5;                 // How many times it repeats
const unsigned long START_DELAY_MS = 1000; // Wait after the button (ms)
const int PRESS_LIMIT = 100;              // Below this value means pressed
const unsigned long POLL_MS = 20;         // How often the button is checked (ms)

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

// Stops both motors.
void stopMotors() {
  motorLeft.stop();
  motorRight.stop();
}

// The flasher: one LED is red and the other blue. Red is on the right when redOnRight is true.
void showFlasher(bool redOnRight) {
  if (redOnRight) {
    led.setColor(RIGHT_LED, LEVEL, 0, 0);
    led.setColor(LEFT_LED, 0, 0, LEVEL);
  } else {
    led.setColor(RIGHT_LED, 0, 0, LEVEL);
    led.setColor(LEFT_LED, LEVEL, 0, 0);
  }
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
  forward(SPEED);
  // The motors keep turning while tone waits, so the robot drives on while the siren sounds.
  for (uint8_t i = 0; i < CYCLES; i++) {
    showFlasher(true);
    buzzer.tone(SIREN_HIGH_HZ, STEP_MS);
    showFlasher(false);
    buzzer.tone(SIREN_LOW_HZ, STEP_MS);
  }
  stopMotors();
  led.setColor(ALL_LEDS, 0, 0, 0);        // Turn off
  led.show();
}
