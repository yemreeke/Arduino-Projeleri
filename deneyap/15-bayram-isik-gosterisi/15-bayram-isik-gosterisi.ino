// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Bayram Işık Gösterisi: Butonla Değişen Üç Kırmızı Beyaz RGB LED Efekti
// ─────────────────────────────────────────
// Kartın üzerindeki RGB LED bayrak renkleriyle, kırmızı ve beyazla ışık
// gösterisi yapar. Üç efekt var: kırmızıdan beyaza yumuşak dalga, kırmızı
// ve beyazın sırayla yanması, kırmızı zeminde beyaz parıltı. Karttaki
// butona her basışta sıradaki efekte geçilir. Ek parça gerekmez. Seri Port
// Ekranı'nda (115200) efektin adı yazar.
//
// Pinler:
//   D15 (GPKEY) -> Kart üstü buton, basınca LOW
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ AYARLAR ============
const unsigned long DEBOUNCE_MS = 50;     // Sıçrama bekleme süresi (ms)
const int BRIGHTNESS = 64;                // En yüksek parlaklık (0-255)
const unsigned long WAVE_MS = 3000;       // Dalganın bir turu (ms)
const unsigned long SWAP_MS = 500;        // Sırayla yanmada bir renk (ms)
const unsigned long SPARKLE_MS = 2000;    // Parıltı turu (ms)
const unsigned long FLASH_MS = 80;        // Bir parıltı (ms)
const int EFFECT_COUNT = 3;               // Efekt sayısı

const char *EFFECT_NAMES[EFFECT_COUNT] = {
  "Dalga", "Sırayla", "Parıltı"
};

int effect = 0;                           // Seçili efekt
unsigned long effectStartMs = 0;          // Efektin başladığı an
uint8_t shownRed = 255;                   // LED'deki son renk
uint8_t shownGreen = 255;
uint8_t shownBlue = 255;
int lastReading = HIGH;                   // Son ham okuma
int buttonState = HIGH;                   // Sıçraması ayıklanmış durum
unsigned long lastChangeMs = 0;           // Ham okumanın son değiştiği an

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

// Renk değiştiyse LED'e yazar; aynı rengi tekrar tekrar göndermez.
void showColor(uint8_t red, uint8_t green, uint8_t blue) {
  if (red != shownRed || green != shownGreen || blue != shownBlue) {
    setColor(red, green, blue);
    shownRed = red;
    shownGreen = green;
    shownBlue = blue;
  }
}

// Butona basıldığı anı bir kez döndürür. Okuma DEBOUNCE_MS boyunca değişmeden kalırsa gerçek bir
// değişimdir; yalnız HIGH'tan LOW'a geçiş basış sayılır.
bool buttonPressed() {
  int reading = digitalRead(PIN_BUTTON);
  if (reading != lastReading) {           // Okuma değişti, süreyi yeniden başlat
    lastChangeMs = millis();
    lastReading = reading;
  }
  if (millis() - lastChangeMs >= DEBOUNCE_MS && reading != buttonState) {
    buttonState = reading;
    return buttonState == LOW;
  }
  return false;
}

// Seçili efektin t milisaniyedeki rengini hesaplar ve gösterir.
void showEffect(unsigned long t) {
  if (effect == 0) {
    // Dalga: yeşil ve mavi birlikte 0'dan BRIGHTNESS'a çıkıp iner, kırmızı hep açık: kırmızı ->
    // beyaz -> kırmızı.
    unsigned long p = t % WAVE_MS;
    unsigned long half = WAVE_MS / 2;
    uint8_t level = p < half ? p * BRIGHTNESS / half : (WAVE_MS - p) * BRIGHTNESS / half;
    showColor(BRIGHTNESS, level, level);
  } else if (effect == 1) {
    if ((t / SWAP_MS) % 2 == 0) {
      showColor(BRIGHTNESS, 0, 0);        // Kırmızı
    } else {
      showColor(BRIGHTNESS, BRIGHTNESS, BRIGHTNESS);   // Beyaz
    }
  } else {
    // Parıltı: kırmızı zeminde turun başında iki kısa beyaz parlama.
    unsigned long p = t % SPARKLE_MS;
    if (p < FLASH_MS || (p >= 3 * FLASH_MS && p < 4 * FLASH_MS)) {
      showColor(BRIGHTNESS, BRIGHTNESS, BRIGHTNESS);
    } else {
      showColor(BRIGHTNESS, 0, 0);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // Basılı değilken HIGH
  effectStartMs = millis();
  Serial.println(EFFECT_NAMES[effect]);
}

void loop() {
  if (buttonPressed()) {
    effect = (effect + 1) % EFFECT_COUNT;
    effectStartMs = millis();
    Serial.println(EFFECT_NAMES[effect]);
  }
  showEffect(millis() - effectStartMs);
}
