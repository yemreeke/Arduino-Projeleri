// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 PWM ile LED Soldurma (Fade)
// ─────────────────────────────────────────
// analogWrite() ile PWM üretip LED'in parlaklığını 0'dan 255'e yavaşça
// artırır, sonra yine yavaşça 0'a indirir.
//
// Pinler:
//   GPIO 5 -> Mavi LED (330 ohm dirençle)
//   GND    -> LED'in kısa bacağı (katot)

const int LED_PIN = 5;   // PWM çıkışı

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  // Yavaşça yak
  for (int brightness = 0; brightness <= 255; brightness++) {
    analogWrite(LED_PIN, brightness);
    delay(8);   // Adım başına 8 ms, toplam ~2 sn
  }
  // Yavaşça söndür
  for (int brightness = 255; brightness >= 0; brightness--) {
    analogWrite(LED_PIN, brightness);
    delay(8);
  }
}
