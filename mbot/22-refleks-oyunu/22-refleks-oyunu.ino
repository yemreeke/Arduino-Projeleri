// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Refleks Oyunu: Işık Yanınca Butona Bas
// ─────────────────────────────────────────
// Refleks oyunu: butona basınca LED'ler söner ve rastgele bir süre sonra
// beyaz yanar. Işığı görünce butona olabildiğince hızlı bas. Tepki süren
// milisaniye olarak Seri Port Ekranı'na yazılır, LED'ler hızına göre
// yeşil, sarı ya da kırmızı yanar. Işıktan önce basarsan LED'ler kırmızı
// yanar ve buzzer kalın bir ses çıkarır. Ek parça gerekmez.
//
// Pinler:
//   D13 (PORT_7) -> Kart üstü 2 RGB LED
//   D8 -> Kart üstü buzzer
//   A7 -> Kart üstü buton

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Kart üstü buton
const uint8_t PIN_LIGHT = A6;             // Kart üstü ışık sensörü
const uint8_t LED_COUNT = 2;              // Kart üstündeki LED sayısı
const uint8_t ALL_LEDS = 0;               // 0 numara iki LED'i birden seçer

// ============ AYARLAR ============
const unsigned long MIN_WAIT_MS = 1500;   // Işıktan önce en kısa bekleme (ms)
const unsigned long MAX_WAIT_MS = 4000;   // Işıktan önce en uzun bekleme (ms)
const unsigned long FAST_MS = 300;        // Bundan hızlısı yeşil (ms)
const unsigned long GOOD_MS = 500;        // Bundan hızlısı sarı (ms)
const unsigned long RESULT_MS = 1500;     // Sonucun ekranda kalma süresi (ms)
const uint16_t GO_HZ = 1568;              // Işık yanınca bip (Hz)
const unsigned long GO_MS = 40;           // Bir bip süresi (ms)
const uint16_t EARLY_HZ = 220;            // Erken basma sesi (Hz)
const unsigned long EARLY_MS = 500;       // Erken basma sesinin süresi (ms)
const uint8_t LEVEL = 60;                 // Parlaklık, 0-255
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek

MeRGBLed led(PORT_7, LED_COUNT);
MeBuzzer buzzer;

// Butona basılıysa true döner. Buton A7'yi GND'ye çeker, bu yüzden basılıyken okunan değer
// küçüktür.
bool isPressed() {
  return analogRead(PIN_BUTTON) < PRESS_LIMIT;
}

// İki LED'i de aynı renge boyar ve gösterir.
void showAll(uint8_t r, uint8_t g, uint8_t b) {
  led.setColor(ALL_LEDS, r, g, b);
  led.show();
}

// Buton bırakılana kadar bekler.
void waitForRelease() {
  while (isPressed()) {
    delay(1);
  }
}

void setup() {
  Serial.begin(9600);
  // Işık sensörünün değeri her açılışta biraz farklıdır; rastgele sayılar her oyunda başka olsun
  // diye tohum olarak kullanılır.
  randomSeed(analogRead(PIN_LIGHT));
}

void loop() {
  // Hazır: LED'ler mavi yanar. Turu başlatmak için butona bas.
  showAll(0, 0, LEVEL);
  while (!isPressed()) {
    delay(1);
  }
  waitForRelease();
  showAll(0, 0, 0);

  // Rastgele bekleme. Bu sırada butona basmak erken basmadır.
  unsigned long waitMs = random(MIN_WAIT_MS, MAX_WAIT_MS);
  unsigned long start = millis();
  while (millis() - start < waitMs) {
    if (isPressed()) {
      showAll(LEVEL, 0, 0);
      buzzer.tone(EARLY_HZ, EARLY_MS);
      waitForRelease();
      delay(RESULT_MS);
      return;
    }
    delay(1);
  }

  // Işık! Süre LED'lerin yandığı andan itibaren sayılır.
  showAll(LEVEL, LEVEL, LEVEL);
  unsigned long shownAt = millis();
  buzzer.tone(GO_HZ, GO_MS);
  while (!isPressed()) {
    delay(1);
  }
  unsigned long reaction = millis() - shownAt;
  Serial.println(reaction);

  // Sonuç rengi: hızlı yeşil, orta sarı, yavaş kırmızı.
  if (reaction < FAST_MS) {
    showAll(0, LEVEL, 0);
  } else if (reaction < GOOD_MS) {
    showAll(LEVEL, LEVEL, 0);
  } else {
    showAll(LEVEL, 0, 0);
  }
  waitForRelease();
  delay(RESULT_MS);
}
