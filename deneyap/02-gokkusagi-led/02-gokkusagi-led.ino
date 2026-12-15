// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Gökkuşağı LED: RGB LED ile Renk Geçişi ve Renk Karışımı
// ─────────────────────────────────────────
// Kartın üzerindeki RGB LED kırmızıdan sarıya, yeşile, camgöbeğine,
// maviye, mora ve yeniden kırmızıya yumuşakça geçer; bir tur 7.2 saniye
// sürer. Ek parça gerekmez. Seri Port Ekranı'nda (115200) her ana rengin
// adı yazar.
//
// Pinler:
//   D9 (RGBLED) -> Kart üstü RGB LED

// ============ AYARLAR ============
const int BRIGHTNESS = 64;                // En yüksek parlaklık (0-255)
const unsigned long STEP_MS = 20;         // İki renk adımı arası (ms)

// Her 60 derecelik dilimin başındaki ana renk.
const char *COLOR_NAMES[] = {
  "Kırmızı", "Sarı", "Yeşil", "Camgöbeği", "Mavi", "Mor"
};

int hue = 0;                              // Renk tonu, 0-359 derece

// Rengi kartın LED'ine yazar. Adreslenebilir LED'li kartlarda (1A v2 gibi) rgbLedWrite, üç bacaklı
// RGB LED'li kartlarda (Deneyap Kart, Mini) her bacağa ayrı analogWrite kullanılır. İlk Deneyap
// Kart'ta LED ortak anotludur, LOW ile yanar: değerler 255'ten çıkarılarak ters çevrilir.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#ifdef RGB_BUILTIN
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  analogWrite(LEDR, 255 - red);
  analogWrite(LEDG, 255 - green);
  analogWrite(LEDB, 255 - blue);
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// Ton (0-359) -> renk. Her 60 derecede bir renk artar ya da azalır, diğerleri sabit kalır.
void showHue(int h) {
  int rise = (h % 60) * BRIGHTNESS / 60;  // 0'dan BRIGHTNESS'a
  int fall = BRIGHTNESS - rise;           // BRIGHTNESS'tan 0'a
  switch (h / 60) {
    case 0: setColor(BRIGHTNESS, rise, 0); break;   // Kırmızı -> sarı
    case 1: setColor(fall, BRIGHTNESS, 0); break;   // Sarı -> yeşil
    case 2: setColor(0, BRIGHTNESS, rise); break;   // Yeşil -> camgöbeği
    case 3: setColor(0, fall, BRIGHTNESS); break;   // Camgöbeği -> mavi
    case 4: setColor(rise, 0, BRIGHTNESS); break;   // Mavi -> mor
    default: setColor(BRIGHTNESS, 0, fall); break;  // Mor -> kırmızı
  }
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);                      // LED sönük başlasın
}

void loop() {
  if (hue % 60 == 0) {
    Serial.println(COLOR_NAMES[hue / 60]);
  }
  showHue(hue);
  hue = (hue + 1) % 360;                  // 359'dan sonra 0
  delay(STEP_MS);
}
