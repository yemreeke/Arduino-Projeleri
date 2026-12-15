// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Parking Sensor: Beeps That Speed Up as You Get Closer
// ─────────────────────────────────────────
// The mBot works like a car's parking sensor: as the object in front gets
// closer the beeps come faster, very close the sound becomes continuous,
// and far away the robot stays quiet. No extra parts are needed.
//
// Pins:
//   D8 -> Onboard buzzer
//   PORT_3 (A3) -> Ultrasonic sensor

#include <MeMCore.h>

// ============ SETTINGS ============
const float NEAR_CM = 8;                  // Continuous sound limit (cm)
const float FAR_CM = 60;                  // Silence limit (cm)
const uint16_t BEEP_HZ = 1000;            // Beep frequency (Hz)
const unsigned long BEEP_MS = 60;         // Length of one beep (ms)
const unsigned long MIN_GAP_MS = 40;      // Wait between beeps when closest (ms)
const unsigned long MAX_GAP_MS = 600;     // Wait between beeps when farthest (ms)
const unsigned long READ_MS = 100;        // Time between readings (ms)

MeBuzzer buzzer;
MeUltrasonicSensor ultrasonic(PORT_3);

void setup() {
}

void loop() {
  float cm = ultrasonic.distanceCm();     // Distance in centimeters
  if (cm > FAR_CM) {
    delay(READ_MS);
    return;
  }
  buzzer.tone(BEEP_HZ, BEEP_MS);
  if (cm > NEAR_CM) {
    // map turns the distance into a waiting time: the closer the object, the shorter the wait.
    delay(map((long)cm, (long)NEAR_CM, (long)FAR_CM, MIN_GAP_MS, MAX_GAP_MS));
  }
}
