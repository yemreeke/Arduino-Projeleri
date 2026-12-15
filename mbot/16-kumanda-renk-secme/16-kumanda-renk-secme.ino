// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Kumandayla Renk Seçme: Her Tuşa Bir Renk
// ─────────────────────────────────────────
// mBot'un kızılötesi kumandasındaki sayı tuşları karttaki iki LED'in
// rengini seçer: 1 kırmızı, 2 yeşil, 3 mavi, 4 sarı, 5 mor, 6 turkuaz, 7
// beyaz; 0 LED'leri söndürür. Ek parça gerekmez.
//
// Pinler:
//   D13 (PORT_7) -> Kart üstü 2 RGB LED
//   D2 -> Kart üstü kumanda alıcısı

#include <MeMCore.h>

const uint8_t LED_COUNT = 2;              // Kart üstündeki LED sayısı
const uint8_t ALL_LEDS = 0;               // 0 numara iki LED'i birden seçer

// ============ AYARLAR ============
const uint8_t LEVEL = 60;                 // Parlaklık, 0-255

// Kumanda tuşları ve renk tablosu: aynı sıradaki tuş aynı sıradaki rengi yakar. Tuşlar 1'den 7'ye
// ve 0. Üç sayı kırmızı, yeşil ve mavinin yanıp yanmadığını söyler (1 yanık, 0 sönük).
const uint8_t KEYS[] = {IR_BUTTON_1, IR_BUTTON_2, IR_BUTTON_3, IR_BUTTON_4,
                        IR_BUTTON_5, IR_BUTTON_6, IR_BUTTON_7, IR_BUTTON_0};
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
const uint8_t KEY_COUNT = sizeof(KEYS) / sizeof(KEYS[0]);

MeRGBLed led(PORT_7, LED_COUNT);
MeIR ir;

// Tablodaki rengi iki LED'e birden yazar ve gösterir.
void showColor(uint8_t index) {
  led.setColor(ALL_LEDS, COLORS[index][0] * LEVEL, COLORS[index][1] * LEVEL, COLORS[index][2] * LEVEL);
  led.show();
}

void setup() {
  ir.begin();                             // Kumanda alıcısını başlat
  showColor(KEY_COUNT - 1);               // LED'ler sönük başlasın
}

void loop() {
  // decode, kumandadan yeni bir tuş geldiyse true döner; tuşun kodu value içindedir.
  if (ir.decode()) {
    uint8_t code = (ir.value >> 16) & 0xff;
    for (uint8_t i = 0; i < KEY_COUNT; i++) {
      if (code == KEYS[i]) {
        showColor(i);
      }
    }
  }
}
