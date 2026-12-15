// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Hırsız Alarmı: Yaklaşan Olursa Öt ve Yanıp Sön
// ─────────────────────────────────────────
// mBot bir odanın bekçisi olur: önüne 30 santimetreden yakın biri gelirse
// buzzer iki tonlu alarm çalar ve LED'ler kırmızı yanıp söner. Beklerken
// LED'ler sönük yeşil yanar. Ek parça gerekmez.
//
// Pinler:
//   D13 (PORT_7) -> Kart üstü 2 RGB LED
//   D8 -> Kart üstü buzzer
//   PORT_3 (A3) -> Ultrasonik sensör

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Kart üstündeki LED sayısı
const uint8_t ALL_LEDS = 0;               // 0 numara iki LED'i birden seçer

// ============ AYARLAR ============
const float ALARM_CM = 30;                // Bundan yakını alarm çalar (cm)
const unsigned long ARM_MS = 3000;        // Kurulma süresi, bu arada uzaklaş (ms)
const uint16_t HIGH_HZ = 1400;            // Sirenin ince sesi (Hz)
const uint16_t LOW_HZ = 900;              // Sirenin kalın sesi (Hz)
const unsigned long BEEP_MS = 150;        // Bir bip süresi (ms)
const uint8_t ALARM_ROUNDS = 8;           // Kaç kez yinelenir
const uint8_t LEVEL = 60;                 // Parlaklık, 0-255
const uint8_t GUARD_LEVEL = 10;           // Bekleme ışığının parlaklığı, 0-255
const unsigned long READ_MS = 100;        // Ölçüm aralığı (ms)

MeRGBLed led(PORT_7, LED_COUNT);
MeBuzzer buzzer;
MeUltrasonicSensor ultrasonic(PORT_3);

// İki LED'i de aynı renge boyar ve gösterir.
void showAll(uint8_t r, uint8_t g, uint8_t b) {
  led.setColor(ALL_LEDS, r, g, b);
  led.show();
}

void setup() {
  // Kurulma: LED'ler sarı yanar. Bu sürede robotun önünden çekil; sonra bekçilik başlar.
  showAll(LEVEL, LEVEL, 0);
  delay(ARM_MS);
  showAll(0, GUARD_LEVEL, 0);
}

void loop() {
  float cm = ultrasonic.distanceCm();     // Mesafe, santimetre
  if (cm < ALARM_CM) {
    // Alarm: her turda LED'ler kırmızıyken ince ses, sönükken kalın ses çalar. tone ses bitene
    // kadar beklediği için ışık sesle aynı hızda yanıp söner.
    for (uint8_t i = 0; i < ALARM_ROUNDS; i++) {
      showAll(LEVEL, 0, 0);
      buzzer.tone(HIGH_HZ, BEEP_MS);
      showAll(0, 0, 0);
      buzzer.tone(LOW_HZ, BEEP_MS);
    }
    showAll(0, GUARD_LEVEL, 0);           // Yeniden beklemeye geç
  }
  delay(READ_MS);
}
