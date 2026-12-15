// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Gizli Vuruş Şifresi: Kısa ve Uzun Basışlarla Ritim Kilidi
// ─────────────────────────────────────────
// Kartın butonuna bir ritimle bas: kısa ve uzun basışlar bir şifre
// oluşturur. Varsayılan şifre kısa, kısa, uzun. 1.5 saniye basmazsan şifre
// biter ve kontrol edilir: doğruysa LED 2 saniye yeşil yanar, yanlışsa
// kırmızı hızla yanıp söner. Seri Port Ekranı'nda (115200) her basış ve
// sonuç yazar.
//
// Pinler:
//   D15 (GPKEY) -> Kart üstü buton, basınca LOW
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ AYARLAR ============
const char SECRET_CODE[] = "SSL";         // S = kısa, L = uzun
const unsigned long LONG_MS = 400;        // Bu süre ve üstü uzun basış (ms)
const unsigned long END_MS = 1500;        // Bu kadar sessizlik şifreyi bitirir (ms)
const unsigned long RESULT_MS = 2000;     // Sonucun görünme süresi (ms)
const unsigned long DEBOUNCE_MS = 50;     // Sıçrama bekleme süresi (ms)
const int MAX_KNOCKS = 8;                 // En fazla basış

char entered[MAX_KNOCKS + 1];             // Girilen ritim
int knockCount = 0;                       // Girilen basış sayısı
unsigned long pressStartMs = 0;           // Basışın başladığı an
unsigned long lastReleaseMs = 0;          // Son bırakma anı
unsigned long resultStartMs = 0;          // Sonucun başladığı an
int result = 0;                           // 0 yok, 1 doğru, 2 yanlış
int lastReading = HIGH;                   // Son ham okuma
int buttonState = HIGH;                   // Sıçraması ayıklanmış durum
unsigned long lastChangeMs = 0;           // Okumanın son değiştiği an
int ledColor = -1;                        // LED'e son yazılan renk

// Rengi kartın LED'ine yazar. Adreslenebilir LED'li kartlarda rgbLedWrite, Mini'de üç bacağa ayrı
// analogWrite kullanılır. Deneyap Kart'ta kırmızı ve yeşil bacak Seri Port'un RX/TX pinleriyle
// ortak olduğu için yalnız mavi bacak kullanılır.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#if defined(RGB_BUILTIN)
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  // Deneyap Kart'ta LED LOW ile yanar (ortak anot)
  uint8_t level = red > green ? red : green;
  analogWrite(LEDB, 255 - (blue > level ? blue : level));
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// LED'i yakar: 0 sönük, 1 mavi (basılı), 2 yeşil, 3 kırmızı. Aynı renk iki kez yazılmaz.
void showColor(int color) {
  if (color == ledColor) return;
  ledColor = color;
  if (color == 1) setColor(0, 0, 32);     // Mavi
  else if (color == 2) setColor(0, 64, 0); // Yeşil
  else if (color == 3) setColor(64, 0, 0); // Kırmızı
  else setColor(0, 0, 0);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // Basılı değilken HIGH
  showColor(0);                           // LED sönük başlasın
  Serial.println("Şifreyi butonla vur");
}

void loop() {
  unsigned long now = millis();

  // Sonuç gösterilirken butona bakılmaz; süre dolunca yeni şifreye hazırdır.
  if (result != 0) {
    if (now - resultStartMs >= RESULT_MS) {
      result = 0;
    } else if (result == 1) {
      showColor(2);                       // Doğru: sürekli yeşil
    } else {
      showColor((now - resultStartMs) % 200 < 100 ? 3 : 0);   // Yanlış: hızlı kırmızı
    }
    return;
  }

  // ============ BUTON ============
  int reading = digitalRead(PIN_BUTTON);
  if (reading != lastReading) {           // Okuma değişti
    lastChangeMs = now;
    lastReading = reading;
  }
  if (now - lastChangeMs >= DEBOUNCE_MS && reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {             // Basıldı
      pressStartMs = now;
    } else if (knockCount < MAX_KNOCKS) { // Bırakıldı: kısa mı uzun mu?
      bool isLong = now - pressStartMs >= LONG_MS;
      entered[knockCount] = isLong ? 'L' : 'S';
      knockCount++;
      lastReleaseMs = now;
      if (isLong) Serial.println("Uzun");
      else Serial.println("Kısa");
    }
  }
  showColor(buttonState == LOW ? 1 : 0);  // Basılıyken mavi

  // ============ KONTROL ============
  if (knockCount > 0 && buttonState == HIGH && now - lastReleaseMs >= END_MS) {
    entered[knockCount] = '\0';           // Metni bitir
    if (strcmp(entered, SECRET_CODE) == 0) {
      result = 1;
      Serial.println("Doğru şifre!");
    } else {
      result = 2;
      Serial.println("Yanlış şifre");
    }
    resultStartMs = now;
    knockCount = 0;
  }
}
