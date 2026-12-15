// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Mesafe Ölçer: Ultrasonik Sensörle Santimetre
// ─────────────────────────────────────────
// mBot'un önündeki ultrasonik sensör karşısındaki cismin uzaklığını ölçer
// ve sonucu Seri Port'a santimetre olarak yazar. Önünde bir şey yoksa üç
// çizgi yazılır. Ek parça gerekmez.
//
// Pinler:
//   PORT_3 (A3) -> Ultrasonik sensör

#include <MeMCore.h>

// ============ AYARLAR ============
const unsigned long READ_MS = 200;        // Ölçüm aralığı (ms)
const float MAX_CM = 400;                 // En uzak ölçüm (cm)

MeUltrasonicSensor ultrasonic(PORT_3);

void setup() {
  Serial.begin(9600);
}

void loop() {
  float cm = ultrasonic.distanceCm();     // Mesafe, santimetre
  // Önünde bir şey yoksa ya da cisim çok uzaktaysa sensör 400 döndürür; o zaman çizgi yazılır.
  if (cm >= MAX_CM) {
    Serial.println("---");
  } else {
    Serial.print(cm, 1);
    Serial.println(" cm");
  }
  delay(READ_MS);
}
