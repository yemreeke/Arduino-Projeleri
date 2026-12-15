// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 Buton ile LED Kontrol (Push)
// ─────────────────────────────────────────
// Butona basılı tutulduğu sürece LED yanar, bırakılınca söner. Buton pini
// dahili pull-up ile okunur (INPUT_PULLUP), harici direnç gerekmez.
//
// Pinler:
//   GPIO 5 -> Kırmızı LED (220 ohm dirençle)
//   GPIO 4 -> Buton (diğer ucu GND)

const int LED_PIN = 5;      // LED çıkışı
const int BUTTON_PIN = 4;   // Buton girişi

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // Basılmadığında HIGH okunur
}

void loop() {
  // Basılı buton pini GND'ye çeker: LOW = basılı
  if (digitalRead(BUTTON_PIN) == LOW) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }
}
