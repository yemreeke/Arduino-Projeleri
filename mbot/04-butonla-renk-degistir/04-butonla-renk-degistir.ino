// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Butonla Renk Değiştir: Her Basışta Yeni Renk
// ─────────────────────────────────────────
// mBot'un kartındaki butona her basışta iki RGB LED sıradaki renge geçer:
// kırmızı, yeşil, mavi, sarı, mor, turkuaz, beyaz ve sönük. Butonu basılı
// tutmak rengi yeniden değiştirmez; her basış tek renk ilerletir. Ek parça
// gerekmez.
//
// Pinler:
//   D13 (PORT_7) -> Kart üstü 2 RGB LED
//   A7 -> Kart üstü buton

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Kart üstündeki LED sayısı
const uint8_t ALL_LEDS = 0;               // 0 numara iki LED'i birden seçer
const uint8_t PIN_BUTTON = A7;            // Kart üstü buton

// ============ AYARLAR ============
const uint8_t LEVEL = 60;                 // Parlaklık, 0-255
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek
const unsigned long DEBOUNCE_MS = 30;     // Buton titreşimi için bekleme (ms)

// Renk tablosu: her satır bir renk. Üç sayı kırmızı, yeşil ve mavinin yanıp yanmadığını söyler (1
// yanık, 0 sönük).
const uint8_t COLORS[][3] = {
  {1, 0, 0},                              // Kırmızı
  {0, 1, 0},                              // Yeşil
  {0, 0, 1},                              // Mavi
  {1, 1, 0},                              // Sarı
  {1, 0, 1},                              // Mor
  {0, 1, 1},                              // Turkuaz
  {1, 1, 1},                              // Beyaz
  {0, 0, 0},                              // Sönük
};
const uint8_t COLOR_COUNT = sizeof(COLORS) / sizeof(COLORS[0]);

MeRGBLed led(PORT_7, LED_COUNT);
uint8_t colorIndex = COLOR_COUNT - 1;     // Tablodaki yer; sönükten başlar
bool wasPressed = false;                  // Önceki okumada basılı mıydı

// Butona basılıysa true döner. Buton A7'yi GND'ye çeker, bu yüzden basılıyken okunan değer
// küçüktür.
bool isPressed() {
  return analogRead(PIN_BUTTON) < PRESS_LIMIT;
}

// Tablodaki rengi iki LED'e birden yazar ve gösterir.
void showColor(uint8_t index) {
  led.setColor(ALL_LEDS, COLORS[index][0] * LEVEL, COLORS[index][1] * LEVEL, COLORS[index][2] * LEVEL);
  led.show();
}

void setup() {
  showColor(colorIndex);                  // LED'ler sönük başlasın
}

void loop() {
  bool pressed = isPressed();
  // Renk yalnız basıldığı anda değişir: şu an basılı, önceki okumada değildi.
  if (pressed && !wasPressed) {
    colorIndex = (colorIndex + 1) % COLOR_COUNT;
    showColor(colorIndex);
  }
  wasPressed = pressed;
  delay(DEBOUNCE_MS);
}
