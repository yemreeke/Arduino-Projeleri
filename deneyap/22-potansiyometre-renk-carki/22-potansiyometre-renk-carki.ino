// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Potansiyometreyle Renk Çarkı: Düğmeyi Çevir, RGB LED Renk Değiştirsin
// ─────────────────────────────────────────
// Potansiyometrenin orta bacağı A0'a bağlı. Düğmeyi çevirdikçe kartın RGB
// LED'i kırmızıdan sarıya, yeşile, maviye, mora ve yeniden kırmızıya giden
// renk çarkında dolaşır. Seri Port Ekranı'nda (115200) seçilen ton derece
// olarak yazar.
//
// Pinler:
//   A0 -> Potansiyometre orta bacak
//   3V3         -> Potansiyometre bir uç
//   GND         -> Potansiyometre diğer uç
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_POT = A0;

// ============ AYARLAR ============
const int BRIGHTNESS = 64;                // En yüksek parlaklık (0-255)
const int DEAD_BAND = 3;                  // Bundan küçük ton değişimini yok say
const unsigned long READ_MS = 50;         // İki okuma arası (ms)

int shownHue = -100;                      // LED'deki ton, -100 henüz yok

// Rengi kartın LED'ine yazar. İlk Deneyap Kart'ta LED ortak anotludur ve LOW ile yanar; ayrıca
// kırmızı ve yeşil bacak Seri Port'un RX/TX pinleridir, bu kartta Seri yazılar kesilebilir.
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
  // 8 okumanın ortalaması titremeyi azaltır. 0-4095 arası değer 0-359 dereceye çevrilir.
  long sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(PIN_POT);
  int hue = map(sum / 8, 0, 4095, 0, 359);

  // Yalnız ton DEAD_BAND kadar değişince LED'i ve Seri Port'u güncelle.
  if (abs(hue - shownHue) >= DEAD_BAND) {
    shownHue = hue;
    showHue(hue);
    Serial.print("Ton (derece): ");
    Serial.println(hue);
  }
  delay(READ_MS);
}
