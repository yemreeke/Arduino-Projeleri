// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile İlk Program: Kart Üstü RGB LED'leri Yak
// ─────────────────────────────────────────
// mBot'un kartındaki (mCore) iki RGB LED önce birlikte kırmızı, yeşil ve
// mavi yanar, sonra sağdaki sarı, soldaki mor olur ve ikisi de söner. Ek
// parça ve kablo gerekmez; kod USB kablosuyla yüklenir.
//
// Pinler:
//   D13 (PORT_7) -> Kart üstü 2 RGB LED

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Kart üstündeki LED sayısı
const uint8_t ALL_LEDS = 0;               // 0 numara iki LED'i birden seçer
const uint8_t RIGHT_LED = 1;              // Sağ LED
const uint8_t LEFT_LED = 2;               // Sol LED

// ============ AYARLAR ============
const uint8_t LEVEL = 60;                 // Parlaklık, 0-255
const unsigned long COLOR_MS = 1000;      // Her rengin süresi (ms)
const unsigned long OFF_MS = 500;         // Sönük bekleme süresi (ms)

MeRGBLed led(PORT_7, LED_COUNT);

// Seçilen LED'e rengi yazar ve hemen gösterir. show() çağrılmadan LED'in rengi değişmez.
void showColor(uint8_t index, uint8_t red, uint8_t green, uint8_t blue) {
  led.setColor(index, red, green, blue);
  led.show();
}

void setup() {
  showColor(ALL_LEDS, 0, 0, 0);           // LED'ler sönük başlasın
}

void loop() {
  showColor(ALL_LEDS, LEVEL, 0, 0);       // Kırmızı
  delay(COLOR_MS);
  showColor(ALL_LEDS, 0, LEVEL, 0);       // Yeşil
  delay(COLOR_MS);
  showColor(ALL_LEDS, 0, 0, LEVEL);       // Mavi
  delay(COLOR_MS);

  // İki LED ayrı ayrı da boyanır: sağdaki sarı, soldaki mor.
  led.setColor(RIGHT_LED, LEVEL, LEVEL, 0);
  led.setColor(LEFT_LED, LEVEL, 0, LEVEL);
  led.show();
  delay(COLOR_MS);

  showColor(ALL_LEDS, 0, 0, 0);           // Söndür
  delay(OFF_MS);
}
