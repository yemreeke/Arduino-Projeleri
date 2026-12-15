// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 Dahili LED Yakma
// ─────────────────────────────────────────
// ESP32 DevKit V1 kartının üzerindeki dahili LED'i 1 sn aralıklarla yakıp
// söndürür. Harici bileşen gerekmez.
//
// Pinler:
//   GPIO 2 -> Dahili LED (kart üzerinde)

const int BUILTIN_LED_PIN = 2;   // DevKit V1'de dahili LED

void setup() {
  pinMode(BUILTIN_LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(BUILTIN_LED_PIN, HIGH);  // LED'i yak
  delay(1000);                          // 1 sn bekle
  digitalWrite(BUILTIN_LED_PIN, LOW);   // LED'i söndür
  delay(1000);
}
