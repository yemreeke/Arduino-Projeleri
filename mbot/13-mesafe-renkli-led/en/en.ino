// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Distance Color LED: Green, Yellow, Red by Distance
// ─────────────────────────────────────────
// As an object gets closer to the front of the mBot, the two LEDs on the
// board change color: green when far, yellow in the middle, red when near.
// No extra parts are needed.
//
// Pins:
//   D13 (PORT_7) -> 2 onboard RGB LEDs
//   PORT_3 (A3) -> Ultrasonic sensor

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Number of LEDs on the board
const uint8_t ALL_LEDS = 0;               // Number 0 picks both LEDs

// ============ SETTINGS ============
const uint8_t LEVEL = 60;                 // Brightness, 0-255
const float NEAR_CM = 20;                 // Closer than this is red (cm)
const float FAR_CM = 50;                  // Farther than this is green (cm)
const unsigned long READ_MS = 100;        // Time between readings (ms)

MeRGBLed led(PORT_7, LED_COUNT);
MeUltrasonicSensor ultrasonic(PORT_3);
uint8_t lastZone = 255;                   // The zone shown last

// Returns the zone number for a distance: 0 near, 1 middle, 2 far.
uint8_t zoneOf(float cm) {
  if (cm < NEAR_CM) {
    return 0;
  }
  if (cm < FAR_CM) {
    return 1;
  }
  return 2;
}

// Writes the color of the zone to both LEDs: near red, middle yellow, far green.
void showZone(uint8_t zone) {
  if (zone == 0) {
    led.setColor(ALL_LEDS, LEVEL, 0, 0);
  } else if (zone == 1) {
    led.setColor(ALL_LEDS, LEVEL, LEVEL, 0);
  } else {
    led.setColor(ALL_LEDS, 0, LEVEL, 0);
  }
  led.show();
}

void setup() {
}

void loop() {
  uint8_t zone = zoneOf(ultrasonic.distanceCm());
  // The LEDs are written only when the zone changes.
  if (zone != lastZone) {
    showZone(zone);
    lastZone = zone;
  }
  delay(READ_MS);
}
