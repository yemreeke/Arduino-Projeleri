// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Polis Çakarı: RGB LED ile Kırmızı Mavi Çakar ve Butonla Hız Seçimi
// ─────────────────────────────────────────
// Kartın üzerindeki RGB LED polis aracı gibi iki kez kırmızı, iki kez mavi
// çakar ve bu hiç durmaz. Karttaki butona her basışta çakar hızlanır:
// yavaş, orta, hızlı, sonra yeniden yavaş. Ek parça gerekmez. Seri Port
// Ekranı'nda (115200) seçilen hız yazar.
//
// Pinler:
//   D15 (GPKEY) -> Kart üstü buton, basınca LOW
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ AYARLAR ============
const unsigned long DEBOUNCE_MS = 50;     // Sıçrama bekleme süresi (ms)
const int SPEED_COUNT = 3;                // Hız sayısı
const unsigned long STEP_MS[SPEED_COUNT] = {120, 80, 50};   // Adım süresi: yavaş, orta, hızlı
const int PATTERN_LENGTH = 8;             // Desendeki adım sayısı

// Çakar deseni: 1 kırmızı, 2 mavi, 0 sönük. İki kırmızı parlama, iki mavi parlama.
const uint8_t PATTERN[PATTERN_LENGTH] = {1, 0, 1, 0, 2, 0, 2, 0};

int speedIndex = 0;                       // Seçili hız (0-2)
int step = 0;                             // Desendeki yer
unsigned long lastStepMs = 0;             // Son adımın anı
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

// Desenin o anki adımını LED'e yazar.
void showStep() {
  if (PATTERN[step] == 1) {
    setColor(64, 0, 0);                   // Kırmızı
  } else if (PATTERN[step] == 2) {
    setColor(0, 0, 64);                   // Mavi
  } else {
    setColor(0, 0, 0);                    // Sönük
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // Basılı değilken HIGH
  showStep();
  lastStepMs = millis();
  Serial.print("Hız: ");
  Serial.println(speedIndex + 1);
}

void loop() {
  // Adım süresi dolunca desende bir ileri git. delay yok, buton her an okunur.
  if (millis() - lastStepMs >= STEP_MS[speedIndex]) {
    lastStepMs += STEP_MS[speedIndex];
    step = (step + 1) % PATTERN_LENGTH;
    showStep();
  }

  if (buttonPressed()) {
    speedIndex = (speedIndex + 1) % SPEED_COUNT;
    Serial.print("Hız: ");
    Serial.println(speedIndex + 1);
  }
}
