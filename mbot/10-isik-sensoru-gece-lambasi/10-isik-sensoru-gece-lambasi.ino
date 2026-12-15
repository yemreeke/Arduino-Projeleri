// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Gece Lambası: Işık Sensörüyle Karanlıkta Yanan LED
// ─────────────────────────────────────────
// mBot'un kartındaki ışık sensörü ortam ışığını ölçer. Ortam kararınca iki
// RGB LED sıcak beyaz yanar, aydınlanınca söner. Ek parça gerekmez.
//
// Pinler:
//   D13 (PORT_7) -> Kart üstü 2 RGB LED
//   A6 (PORT_6) -> Kart üstü ışık sensörü

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Kart üstündeki LED sayısı
const uint8_t ALL_LEDS = 0;               // 0 numara iki LED'i birden seçer

// ============ AYARLAR ============
const int DARK_LIMIT = 300;               // Bu değerin altında lamba yanar
const int BRIGHT_LIMIT = 450;             // Bu değerin üstünde lamba söner
const unsigned long READ_MS = 100;        // Ölçüm aralığı (ms)
// Lamba rengi: kırmızı, yeşil ve mavi (0-255). Bu değerler sıcak beyaz verir.
const uint8_t LAMP_RED = 60;
const uint8_t LAMP_GREEN = 40;
const uint8_t LAMP_BLUE = 12;

MeRGBLed led(PORT_7, LED_COUNT);
MeLightSensor lightSensor(PORT_6);
bool lampOn = false;                      // Lamba şu an yanıyor mu

// Lambayı yakar ya da söndürür ve son durumu aklında tutar.
void setLamp(bool on) {
  if (on) {
    led.setColor(ALL_LEDS, LAMP_RED, LAMP_GREEN, LAMP_BLUE);
  } else {
    led.setColor(ALL_LEDS, 0, 0, 0);
  }
  led.show();
  lampOn = on;
}

void setup() {
  Serial.begin(9600);
  setLamp(false);                         // Lamba sönük başlasın
}

void loop() {
  int light = lightSensor.read();         // 0 karanlık, 1023 çok aydınlık
  Serial.println(light);
  // Lamba sönükken yalnız karanlık eşiğinin altında yanar; yanıkken yalnız aydınlık eşiğinin
  // üstünde söner.
  if (!lampOn && light < DARK_LIMIT) {
    setLamp(true);
  } else if (lampOn && light > BRIGHT_LIMIT) {
    setLamp(false);
  }
  delay(READ_MS);
}
