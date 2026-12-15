// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Elektronik Zar: Butona Bas, LED Sayıyı Göstersin
// ─────────────────────────────────────────
// Kartın üzerindeki butona basınca zar atılır: LED önce hızla titrer,
// sonra 1 ile 6 arasında rastgele bir sayı gelir ve LED o sayı kadar yanıp
// söner. Ek parça gerekmez. Seri Port Ekranı'nda (115200) gelen sayı
// yazar.
//
// Pinler:
//   D15 (GPKEY) -> Kart üstü buton, basınca LOW
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_BUTTON = GPKEY;
const uint8_t PIN_LED = LED_BUILTIN;
// Deneyap Kart'ta LED LOW ile yanar (ortak anot)
#ifdef ARDUINO_DYDK
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;
#else
const uint8_t LED_ON = HIGH;
const uint8_t LED_OFF = LOW;
#endif

// ============ AYARLAR ============
const unsigned long BLINK_ON_MS = 400;    // Sayarken yanık kalma (ms)
const unsigned long BLINK_OFF_MS = 400;   // Sayarken sönük kalma (ms)
const int ROLL_FLICKERS = 8;              // Zar yuvarlanırken titreme sayısı
const unsigned long FLICKER_MS = 50;      // Bir titremenin yarısı (ms)
const unsigned long PAUSE_MS = 1000;      // Titreme ile sayma arası (ms)
const unsigned long DEBOUNCE_MS = 50;     // Sıçrama bekleme süresi (ms)

// Zarı atar: önce LED titrer (zar yuvarlanıyor), sonra 1-6 arası bir sayı seçilir ve LED o kadar
// yanıp söner. random(1, 7) 1 ile 6 arasında bir sayı verir, 7 dahil değildir.
void rollDice() {
  for (int i = 0; i < ROLL_FLICKERS; i++) {
    digitalWrite(PIN_LED, LED_ON);
    delay(FLICKER_MS);
    digitalWrite(PIN_LED, LED_OFF);
    delay(FLICKER_MS);
  }
  delay(PAUSE_MS);

  int value = random(1, 7);
  Serial.print("Zar: ");
  Serial.println(value);

  for (int i = 0; i < value; i++) {       // Sayı kadar yanıp sön
    digitalWrite(PIN_LED, LED_ON);
    delay(BLINK_ON_MS);
    digitalWrite(PIN_LED, LED_OFF);
    delay(BLINK_OFF_MS);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // Basılı değilken HIGH
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // LED sönük başlasın
  Serial.println("Zar atmak için butona bas");
}

void loop() {
  if (digitalRead(PIN_BUTTON) == LOW) {   // LOW = basıldı
    delay(DEBOUNCE_MS);                   // Sıçramayı bekle
    if (digitalRead(PIN_BUTTON) == LOW) {
      rollDice();
      // Buton bırakılana kadar bekle, basılı tutunca zar ikinci kez atılmasın.
      while (digitalRead(PIN_BUTTON) == LOW) {
        delay(10);
      }
      delay(DEBOUNCE_MS);
    }
  }
}
