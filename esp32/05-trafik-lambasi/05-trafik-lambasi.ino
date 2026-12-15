// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 Trafik Lambası
// ─────────────────────────────────────────
// Kırmızı, sarı ve yeşil LED ile trafik lambası döngüsü: kırmızı 3 sn,
// kırmızı + sarı 0.8 sn, yeşil 3 sn, sarı 0.8 sn.
//
// Pinler:
//   GPIO 5  -> Kırmızı LED
//   GPIO 18 -> Sarı LED
//   GPIO 19 -> Yeşil LED
//   Her LED 220 ohm dirençle, katotlar GND'ye

const int RED = 5;      // Kırmızı LED pini
const int YELLOW = 18;  // Sarı LED pini
const int GREEN = 19;   // Yeşil LED pini

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
}

void loop() {
  // Kırmızı
  digitalWrite(RED, HIGH);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, LOW);
  delay(3000);

  // Kırmızı + Sarı
  digitalWrite(YELLOW, HIGH);
  delay(800);

  // Yeşil
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, HIGH);
  delay(3000);

  // Sarı
  digitalWrite(GREEN, LOW);
  digitalWrite(YELLOW, HIGH);
  delay(800);
  digitalWrite(YELLOW, LOW);
}
