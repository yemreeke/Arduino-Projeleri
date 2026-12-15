// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Renk Geçişi: RGB LED'lerde Gökkuşağı
// ─────────────────────────────────────────
// mBot'un kartındaki iki RGB LED gökkuşağı renkleri arasında yumuşakça
// geçer: kırmızıdan yeşile, yeşilden maviye, maviden yine kırmızıya. Sol
// LED renk çemberinde sağdakinin biraz önünden gider, böylece iki LED hep
// farklı tonda yanar. Ek parça gerekmez.
//
// Pinler:
//   D13 (PORT_7) -> Kart üstü 2 RGB LED

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Kart üstündeki LED sayısı
const uint8_t RIGHT_LED = 1;              // Sağ LED
const uint8_t LEFT_LED = 2;               // Sol LED

// ============ AYARLAR ============
const uint8_t LEVEL = 60;                 // Parlaklık, 0-255
const unsigned long STEP_MS = 20;         // İki adım arası bekleme (ms)
const uint8_t LEFT_OFFSET = 64;           // Sol LED'in çemberdeki farkı

MeRGBLed led(PORT_7, LED_COUNT);
uint8_t wheelPos = 0;                     // Renk çemberindeki yer, 0-255

// 0-85 arası bir sayıyı 0-LEVEL arası parlaklığa çevirir.
uint8_t scale(uint8_t part) {
  return (uint16_t)part * LEVEL / 85;
}

// Renk çemberi: 0 kırmızı, 85 yeşil, 170 mavi, 255 yine kırmızı. Aradaki sayılarda bir renk
// azalırken sıradaki renk artar.
void setWheelColor(uint8_t index, uint8_t pos) {
  if (pos < 85) {
    led.setColor(index, LEVEL - scale(pos), scale(pos), 0);
  } else if (pos < 170) {
    pos -= 85;
    led.setColor(index, 0, LEVEL - scale(pos), scale(pos));
  } else {
    pos -= 170;
    led.setColor(index, scale(pos), 0, LEVEL - scale(pos));
  }
}

void setup() {
  led.setColor(0, 0, 0);                  // LED'ler sönük başlasın
  led.show();
}

void loop() {
  setWheelColor(RIGHT_LED, wheelPos);
  setWheelColor(LEFT_LED, (uint8_t)(wheelPos + LEFT_OFFSET));
  led.show();
  wheelPos++;                             // 255'ten sonra yeniden 0 olur
  delay(STEP_MS);
}
