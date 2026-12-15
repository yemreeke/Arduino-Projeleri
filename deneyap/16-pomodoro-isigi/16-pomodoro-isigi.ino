// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Pomodoro Işığı: 25 Dakika Çalışma, 5 Dakika Mola
// ─────────────────────────────────────────
// Ders çalışırken Pomodoro tekniği: butona kısa bas, 25 dakikalık çalışma
// başlar ve LED kırmızı yanar. Süre dolunca 5 dakikalık mola başlar, LED
// yeşil yanıp söner. Mola bitince yeni çalışma kendiliğinden başlar.
// Butona yeniden basınca sayaç durur. Zaman millis ile sayılır. Seri Port
// Ekranı'nda (115200) kalan dakikalar ve biten pomodoro sayısı yazar.
//
// Pinler:
//   D15 (GPKEY) -> Kart üstü buton, basınca LOW
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ AYARLAR ============
const unsigned long WORK_MINUTES = 25;    // Çalışma süresi (dakika)
const unsigned long BREAK_MINUTES = 5;    // Mola süresi (dakika)
const unsigned long DEBOUNCE_MS = 50;     // Sıçrama bekleme süresi (ms)

// Sayacın üç durumu: durdu, çalışma, mola.
enum PomodoroState { STOPPED, WORK, BREAK };
PomodoroState state = STOPPED;

unsigned long phaseStartMs = 0;           // Bu bölümün başladığı an
unsigned long lastMinutesLeft = 0;        // Son yazılan kalan dakika
int pomodoros = 0;                        // Biten çalışma sayısı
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
  analogWrite(LEDB, 255 - (green > red ? green : red));
  (void)blue;
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// LED'i yakar: 0 sönük, 1 kırmızı, 2 yeşil. Aynı renk iki kez yazılmaz.
void showColor(int color) {
  if (color == ledColor) return;
  ledColor = color;
  if (color == 1) setColor(64, 0, 0);     // Kırmızı
  else if (color == 2) setColor(0, 64, 0); // Yeşil
  else setColor(0, 0, 0);
}

// Yeni bir bölüme geçer ve Seri Port'a yazar.
void startPhase(PomodoroState next) {
  state = next;
  phaseStartMs = millis();
  if (next == WORK) {
    lastMinutesLeft = WORK_MINUTES;
    Serial.print("Çalışma başladı, dakika: ");
    Serial.println(WORK_MINUTES);
  } else {
    lastMinutesLeft = BREAK_MINUTES;
    Serial.print("Mola başladı, dakika: ");
    Serial.println(BREAK_MINUTES);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // Basılı değilken HIGH
  showColor(0);                           // LED sönük başlasın
  Serial.println("Başlamak için butona bas");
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
      if (state == STOPPED) {
        startPhase(WORK);
      } else {
        state = STOPPED;
        Serial.println("Durduruldu");
      }
    }
  }

  // ============ ZAMANLAYICI ============
  if (state != STOPPED) {
    unsigned long phaseMs = (state == WORK ? WORK_MINUTES : BREAK_MINUTES) * 60000UL;
    unsigned long elapsed = now - phaseStartMs;
    if (elapsed >= phaseMs) {
      if (state == WORK) {
        pomodoros++;
        Serial.print("Pomodoro bitti, toplam: ");
        Serial.println(pomodoros);
        startPhase(BREAK);
      } else {
        startPhase(WORK);
      }
    } else {
      unsigned long minutesLeft = (phaseMs - elapsed + 59999) / 60000;   // Yukarı yuvarla
      if (minutesLeft != lastMinutesLeft) {
        lastMinutesLeft = minutesLeft;
        Serial.print("Kalan dakika: ");
        Serial.println(minutesLeft);
      }
    }
  }

  // ============ LED ============
  if (state == WORK) {
    showColor(1);                         // Çalışma: sürekli kırmızı
  } else if (state == BREAK) {
    showColor((now - phaseStartMs) % 2000 < 1000 ? 2 : 0);   // Mola: yeşil yanıp söner
  } else {
    showColor(0);
  }
}
