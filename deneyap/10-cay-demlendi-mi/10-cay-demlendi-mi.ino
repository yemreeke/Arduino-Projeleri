// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Çay Demlendi mi? Buton ve LED ile 15 Dakikalık Demleme Sayacı
// ─────────────────────────────────────────
// Çayı demlemeye koyunca kartın butonuna kısa bas: demleme sayacı başlar
// (varsayılan 15 dakika); LED her 2 saniyede bir turuncu yanıp söndükçe
// sayaç çalışıyor demektir. Süre dolunca LED yeşil yanıp söner, kısa bir
// basış onu susturur. Sayaç çalışırken butonu 1 saniye basılı tutarsan
// iptal olur. Zamanlayıcı millis ile çalışır, delay kullanılmaz. Seri Port
// Ekranı'nda (115200) kalan dakikalar yazar.
//
// Pinler:
//   D15 (GPKEY) -> Kart üstü buton, basınca LOW
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ AYARLAR ============
const unsigned long BREW_MINUTES = 15;    // Demleme süresi (dakika)
const unsigned long LONG_PRESS_MS = 1000; // Uzun basış, iptal (ms)
const unsigned long DEBOUNCE_MS = 50;     // Sıçrama bekleme süresi (ms)
const unsigned long BREW_MS = BREW_MINUTES * 60000UL;

// Sayacın üç durumu: bekliyor, demleniyor, hazır.
enum TeaState { WAITING, BREWING, READY };
TeaState state = WAITING;

unsigned long brewStartMs = 0;            // Demlemenin başladığı an
unsigned long lastMinutesLeft = 0;        // Son yazılan kalan dakika
int lastReading = HIGH;                   // Son ham okuma
int buttonState = HIGH;                   // Sıçraması ayıklanmış durum
unsigned long lastChangeMs = 0;           // Okumanın son değiştiği an
unsigned long pressStartMs = 0;           // Basışın başladığı an
bool longPressDone = false;               // Bu basış işlendi mi
int ledColor = -1;                        // LED'e son yazılan renk

// Rengi kartın LED'ine yazar. Adreslenebilir LED'li kartlarda rgbLedWrite, Mini'de üç bacağa ayrı
// analogWrite kullanılır. Deneyap Kart'ta kırmızı ve yeşil bacak Seri Port'un RX/TX pinleriyle
// ortak olduğu için yalnız mavi bacak kullanılır.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#if defined(RGB_BUILTIN)
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  // Deneyap Kart'ta LED LOW ile yanar (ortak anot)
  analogWrite(LEDB, 255 - (green > red ? green : red));
  (void)blue;
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// LED'i duruma göre yakar: 0 sönük, 1 turuncu, 2 yeşil. Aynı renk iki kez yazılmaz.
void showColor(int color) {
  if (color == ledColor) return;
  ledColor = color;
  if (color == 1) setColor(64, 20, 0);    // Turuncu
  else if (color == 2) setColor(0, 64, 0); // Yeşil
  else setColor(0, 0, 0);
}

void startBrewing() {
  state = BREWING;
  brewStartMs = millis();
  lastMinutesLeft = BREW_MINUTES;
  Serial.print("Demleme başladı, dakika: ");
  Serial.println(BREW_MINUTES);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // Basılı değilken HIGH
  showColor(0);                           // LED sönük başlasın
  Serial.println("Çayı demlemeye koy ve butona bas");
}

void loop() {
  unsigned long now = millis();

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
      longPressDone = false;
      if (state == READY) {               // Çay hazırsa LED'i sustur
        state = WAITING;
        longPressDone = true;             // Bırakınca yeni demleme başlamasın
        Serial.println("Afiyet olsun");
      }
    } else if (!longPressDone && state == WAITING) {   // Kısa basış bırakıldı
      startBrewing();
    }
  }
  // Buton LONG_PRESS_MS boyunca basılı kaldıysa uzun basıştır: demleme iptal olur.
  if (buttonState == LOW && !longPressDone && now - pressStartMs >= LONG_PRESS_MS) {
    longPressDone = true;
    if (state == BREWING) {
      state = WAITING;
      Serial.println("İptal edildi");
    }
  }

  // ============ ZAMANLAYICI ============
  if (state == BREWING) {
    unsigned long elapsed = now - brewStartMs;
    if (elapsed >= BREW_MS) {
      state = READY;
      Serial.println("Çay demlendi!");
    } else {
      unsigned long minutesLeft = (BREW_MS - elapsed + 59999) / 60000;   // Yukarı yuvarla
      if (minutesLeft != lastMinutesLeft) {
        lastMinutesLeft = minutesLeft;
        Serial.print("Kalan dakika: ");
        Serial.println(minutesLeft);
      }
    }
  }

  // ============ LED ============
  if (state == BREWING) {
    // 2 sn'de bir 150 ms turuncu
    showColor((now - brewStartMs) % 2000 < 150 ? 1 : 0);
  } else if (state == READY) {
    showColor((now - brewStartMs) % 1000 < 500 ? 2 : 0);   // Yeşil yanıp söner
  } else {
    showColor(0);
  }
}
