// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Tek Tuşla Lamba: Butonla LED Aç Kapa ve Kenar Algılama
// ─────────────────────────────────────────
// Kartın üzerindeki butona bir bas, LED yansın; bir daha bas, sönsün.
// Basılı tutmak durumu değiştirmez, yalnız basma anı sayılır. Butonun
// sıçraması 50 ms beklenerek ayıklanır. Ek parça gerekmez. Seri Port
// Ekranı'nda (115200) lambanın açıldığı ve kapandığı yazar.
//
// Pinler:
//   D15 (GPKEY) -> Kart üstü buton, basınca LOW
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_BUTTON = GPKEY;
const uint8_t PIN_LED = LED_BUILTIN;

// İlk Deneyap Kart'ta RGB LED ortak anotludur, LOW ile yanar; diğer kartlarda HIGH ile yanar.
#ifdef ARDUINO_DYDK
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;
#else
const uint8_t LED_ON = HIGH;
const uint8_t LED_OFF = LOW;
#endif

// ============ AYARLAR ============
const unsigned long DEBOUNCE_MS = 50;     // Sıçrama bekleme süresi (ms)

bool lampOn = false;                      // Lamba açık mı
int lastReading = HIGH;                   // Son ham okuma
int buttonState = HIGH;                   // Sıçraması ayıklanmış durum
unsigned long lastChangeMs = 0;           // Ham okumanın son değiştiği an

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // Basılı değilken HIGH
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // Lamba kapalı başlasın
}

void loop() {
  int reading = digitalRead(PIN_BUTTON);
  if (reading != lastReading) {           // Okuma değişti, süreyi yeniden başlat
    lastChangeMs = millis();
    lastReading = reading;
  }

  // Okuma DEBOUNCE_MS boyunca değişmediyse gerçek bir değişimdir. Yalnız HIGH'tan LOW'a geçiş, yani
  // basma anı lambayı çevirir.
  if (millis() - lastChangeMs >= DEBOUNCE_MS && reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {
      lampOn = !lampOn;                   // Durumu tersine çevir
      digitalWrite(PIN_LED, lampOn ? LED_ON : LED_OFF);
      Serial.println(lampOn ? "Lamba açık" : "Lamba kapalı");
    }
  }
}
