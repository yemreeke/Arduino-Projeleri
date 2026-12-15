// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Distance Meter: Centimeters with the Ultrasonic Sensor
// ─────────────────────────────────────────
// The ultrasonic sensor at the front of the mBot measures how far away the
// object in front of it is and prints the result to the Serial port in
// centimeters. With nothing in front, three dashes are printed. No extra
// parts are needed.
//
// Pins:
//   PORT_3 (A3) -> Ultrasonic sensor

#include <MeMCore.h>

// ============ SETTINGS ============
const unsigned long READ_MS = 200;        // Time between readings (ms)
const float MAX_CM = 400;                 // Farthest reading (cm)

MeUltrasonicSensor ultrasonic(PORT_3);

void setup() {
  Serial.begin(9600);
}

void loop() {
  float cm = ultrasonic.distanceCm();     // Distance in centimeters
  // With nothing in front or the object too far away the sensor returns 400; then dashes are
  // printed.
  if (cm >= MAX_CM) {
    Serial.println("---");
  } else {
    Serial.print(cm, 1);
    Serial.println(" cm");
  }
  delay(READ_MS);
}
