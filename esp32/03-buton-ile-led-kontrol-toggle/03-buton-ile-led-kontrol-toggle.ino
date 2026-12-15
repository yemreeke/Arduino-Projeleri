// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 Buton ile LED Kontrol (Toggle)
// ─────────────────────────────────────────
// Butona her basışta LED'in durumu değişir: yanıyorsa söner, sönükse
// yanar. 50 ms debounce (sıçrama önleme) tek basışta tek değişim sağlar.
//
// Pinler:
//   GPIO 5 -> Kırmızı LED (220 ohm dirençle)
//   GPIO 4 -> Buton (diğer ucu GND)

const int LED_PIN = 5;      // LED çıkışı
const int BUTTON_PIN = 4;   // Buton girişi

bool ledState = false;               // LED şu an yanık mı
bool lastButton = HIGH;              // Önceki buton okuması
bool stableButton = HIGH;            // Kararlı (sıçramasız) buton durumu
unsigned long lastChange = 0;        // Okumanın son değiştiği an (ms)
const unsigned long DEBOUNCE = 50;   // Sıçrama önleme süresi (ms)

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // Basılmadığında HIGH okunur
}

void loop() {
  bool buttonState = digitalRead(BUTTON_PIN);

  // Okuma her değiştiğinde sayacı yeniden başlat
  if (buttonState != lastButton) lastChange = millis();

  // Okuma DEBOUNCE süresince aynı kaldıysa kararlı sayılır. Yalnız kararlı durum LOW'a geçtiğinde
  // (yeni basış) LED bir kez değişir.
  if (millis() - lastChange > DEBOUNCE && buttonState != stableButton) {
    stableButton = buttonState;
    if (stableButton == LOW) {
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
    }
  }
  lastButton = buttonState;
}
