// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile LED Yakma: Dahili RGB LED ile İlk Program
// ─────────────────────────────────────────
// Deneyap Kart'ın üzerindeki LED 1 saniye yanar, 1 saniye söner ve bu hiç
// durmadan tekrarlanır. Ek parça gerekmez, yalnız USB kablosu yeter. Seri
// Port Ekranı'nda (115200) LED'in her yanışı ve sönüşü yazar.
//
// Pinler:
//   D9 (RGBLED) -> Kart üstü RGB LED

// LED_BUILTIN, seçilen kartın üzerindeki LED'in pinidir. 1A v2'de adreslenebilir RGB LED'dir,
// LED_ON yazınca beyaz yanar. Aynı kod 7 Deneyap kartının hepsinde değişmeden çalışır.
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
const unsigned long ON_MS = 1000;         // Yanık kalma süresi (ms)
const unsigned long OFF_MS = 1000;        // Sönük kalma süresi (ms)

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // LED sönük başlasın
}

void loop() {
  digitalWrite(PIN_LED, LED_ON);          // LED'i yak
  Serial.println("LED yandı");
  delay(ON_MS);

  digitalWrite(PIN_LED, LED_OFF);         // LED'i söndür
  Serial.println("LED söndü");
  delay(OFF_MS);
}
