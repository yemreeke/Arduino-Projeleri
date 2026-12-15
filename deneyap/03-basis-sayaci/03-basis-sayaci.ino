// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Basış Sayacı: Kart Üstü Buton ve Renk Değiştiren RGB LED
// ─────────────────────────────────────────
// Kartın üzerindeki butona her basışta sayı bir artar ve RGB LED sıradaki
// renge geçer (kırmızı, yeşil, mavi, sarı, camgöbeği, mor). Butonun
// sıçraması 50 ms beklenerek ayıklanır, bir basış hep bir kez sayılır. Ek
// parça gerekmez. Seri Port Ekranı'nda (115200) basış sayısı yazar.
//
// Pinler:
//   D15 (GPKEY) -> Kart üstü buton, basınca LOW
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_BUTTON = GPKEY;

// ============ AYARLAR ============
const unsigned long DEBOUNCE_MS = 50;     // Sıçrama bekleme süresi (ms)
const int COLOR_COUNT = 6;                // Renk sayısı

// Her basışta sırayla gelen renkler (kırmızı, yeşil, mavi, sarı, camgöbeği, mor), en fazla 64.
const uint8_t COLORS[COLOR_COUNT][3] = {
  {64, 0, 0}, {0, 64, 0}, {0, 0, 64}, {64, 64, 0}, {0, 64, 64}, {64, 0, 64}
};

int pressCount = 0;                       // Basış sayısı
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

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // Basılı değilken HIGH
  setColor(0, 0, 0);                      // LED sönük başlasın
  Serial.println("Butona bas");
}

void loop() {
  int reading = digitalRead(PIN_BUTTON);
  if (reading != lastReading) {           // Okuma değişti, süreyi yeniden başlat
    lastChangeMs = millis();
    lastReading = reading;
  }

  // Okuma DEBOUNCE_MS boyunca değişmediyse gerçek bir değişimdir.
  if (millis() - lastChangeMs >= DEBOUNCE_MS && reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {             // LOW = basıldı
      pressCount++;
      int index = (pressCount - 1) % COLOR_COUNT;
      setColor(COLORS[index][0], COLORS[index][1], COLORS[index][2]);
      Serial.print("Basış: ");
      Serial.println(pressCount);
    }
  }
}
