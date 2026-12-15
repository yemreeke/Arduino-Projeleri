// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Park Sensörü: Yaklaştıkça Sıklaşan Bip
// ─────────────────────────────────────────
// mBot bir arabanın park sensörü gibi çalışır: önündeki cisim yaklaştıkça
// bip sesleri sıklaşır, çok yakında ses kesintisiz olur, uzakta robot
// susar. Ek parça gerekmez.
//
// Pinler:
//   D8 -> Kart üstü buzzer
//   PORT_3 (A3) -> Ultrasonik sensör

#include <MeMCore.h>

// ============ AYARLAR ============
const float NEAR_CM = 8;                  // Kesintisiz ses sınırı (cm)
const float FAR_CM = 60;                  // Sessizlik sınırı (cm)
const uint16_t BEEP_HZ = 1000;            // Bip sesinin frekansı (Hz)
const unsigned long BEEP_MS = 60;         // Bir bip süresi (ms)
const unsigned long MIN_GAP_MS = 40;      // En yakında bipler arası bekleme (ms)
const unsigned long MAX_GAP_MS = 600;     // En uzakta bipler arası bekleme (ms)
const unsigned long READ_MS = 100;        // Ölçüm aralığı (ms)

MeBuzzer buzzer;
MeUltrasonicSensor ultrasonic(PORT_3);

void setup() {
}

void loop() {
  float cm = ultrasonic.distanceCm();     // Mesafe, santimetre
  if (cm > FAR_CM) {
    delay(READ_MS);
    return;
  }
  buzzer.tone(BEEP_HZ, BEEP_MS);
  if (cm > NEAR_CM) {
    // map, mesafeyi bekleme süresine çevirir: cisim yaklaştıkça bekleme kısalır.
    delay(map((long)cm, (long)NEAR_CM, (long)FAR_CM, MIN_GAP_MS, MAX_GAP_MS));
  }
}
