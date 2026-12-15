// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Burglar Alarm: Beep and Flash When Someone Comes Close
// ─────────────────────────────────────────
// The mBot guards a room: if someone comes closer than 30 centimeters in
// front of it, the buzzer sounds a two tone alarm and the LEDs flash red.
// While it waits the LEDs glow dim green. No extra parts are needed.
//
// Pins:
//   D13 (PORT_7) -> 2 onboard RGB LEDs
//   D8 -> Onboard buzzer
//   PORT_3 (A3) -> Ultrasonic sensor

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Number of LEDs on the board
const uint8_t ALL_LEDS = 0;               // Number 0 picks both LEDs

// ============ SETTINGS ============
const float ALARM_CM = 30;                // Closer than this sounds the alarm (cm)
const unsigned long ARM_MS = 3000;        // Arming time, step away meanwhile (ms)
const uint16_t HIGH_HZ = 1400;            // High siren tone (Hz)
const uint16_t LOW_HZ = 900;              // Low siren tone (Hz)
const unsigned long BEEP_MS = 150;        // Length of one beep (ms)
const uint8_t ALARM_ROUNDS = 8;           // How many times it repeats
const uint8_t LEVEL = 60;                 // Brightness, 0-255
const uint8_t GUARD_LEVEL = 10;           // Brightness of the waiting light, 0-255
const unsigned long READ_MS = 100;        // Time between readings (ms)

MeRGBLed led(PORT_7, LED_COUNT);
MeBuzzer buzzer;
MeUltrasonicSensor ultrasonic(PORT_3);

// Paints both LEDs the same color and shows it.
void showAll(uint8_t r, uint8_t g, uint8_t b) {
  led.setColor(ALL_LEDS, r, g, b);
  led.show();
}

void setup() {
  // Arming: the LEDs glow yellow. Step out of the robot's way meanwhile; then the guarding starts.
  showAll(LEVEL, LEVEL, 0);
  delay(ARM_MS);
  showAll(0, GUARD_LEVEL, 0);
}

void loop() {
  float cm = ultrasonic.distanceCm();     // Distance in centimeters
  if (cm < ALARM_CM) {
    // The alarm: in every round the high tone plays while the LEDs are red and the low tone while
    // they are off. tone waits until the sound ends, so the light flashes at the same pace as the
    // sound.
    for (uint8_t i = 0; i < ALARM_ROUNDS; i++) {
      showAll(LEVEL, 0, 0);
      buzzer.tone(HIGH_HZ, BEEP_MS);
      showAll(0, 0, 0);
      buzzer.tone(LOW_HZ, BEEP_MS);
    }
    showAll(0, GUARD_LEVEL, 0);           // Back to waiting
  }
  delay(READ_MS);
}
