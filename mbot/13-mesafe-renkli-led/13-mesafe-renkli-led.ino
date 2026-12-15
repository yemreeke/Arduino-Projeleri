// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Mesafeye Göre Renk Değiştiren LED
// ─────────────────────────────────────────
// mBot'un önüne bir cisim yaklaştıkça karttaki iki LED renk değiştirir:
// uzakta yeşil, ortada sarı, yakında kırmızı. Ek parça gerekmez.
//
// Pinler:
//   D13 (PORT_7) -> Kart üstü 2 RGB LED
//   PORT_3 (A3) -> Ultrasonik sensör

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Kart üstündeki LED sayısı
const uint8_t ALL_LEDS = 0;               // 0 numara iki LED'i birden seçer

// ============ AYARLAR ============
const uint8_t LEVEL = 60;                 // Parlaklık, 0-255
const float NEAR_CM = 20;                 // Bundan yakını kırmızı (cm)
const float FAR_CM = 50;                  // Bundan uzağı yeşil (cm)
const unsigned long READ_MS = 100;        // Ölçüm aralığı (ms)

MeRGBLed led(PORT_7, LED_COUNT);
MeUltrasonicSensor ultrasonic(PORT_3);
uint8_t lastZone = 255;                   // Son gösterilen bölge

// Mesafeye göre bölge numarası döner: 0 yakın, 1 orta, 2 uzak.
uint8_t zoneOf(float cm) {
  if (cm < NEAR_CM) {
    return 0;
  }
  if (cm < FAR_CM) {
    return 1;
  }
  return 2;
}

// Bölgenin rengini iki LED'e yazar: yakın kırmızı, orta sarı, uzak yeşil.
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
  // LED'lere yalnız bölge değişince yazılır.
  if (zone != lastZone) {
    showZone(zone);
    lastZone = zone;
  }
  delay(READ_MS);
}
