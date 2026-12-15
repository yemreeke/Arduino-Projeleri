// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 RGB LED Kontrolü
// ─────────────────────────────────────────
// Ortak katotlu RGB LED'in R, G ve B bacaklarına analogWrite() ile PWM
// verilerek 7 renk sırayla 0.8 sn gösterilir.
//
// Pinler:
//   GPIO 5  -> R bacağı
//   GPIO 18 -> G bacağı
//   GPIO 19 -> B bacağı
//   GND     -> Ortak katot (en uzun bacak)
//   R, G, B bacaklarının her biri 330 ohm dirençle

const int RED = 5;
const int GREEN = 18;
const int BLUE = 19;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);
}

// Rengi ayarla, her kanal 0-255
void setColor(int r, int g, int b) {
  analogWrite(RED, r);
  analogWrite(GREEN, g);
  analogWrite(BLUE, b);
}

void loop() {
  setColor(255, 0, 0);   delay(800); // Kırmızı
  setColor(0, 255, 0);   delay(800); // Yeşil
  setColor(0, 0, 255);   delay(800); // Mavi
  setColor(255, 255, 0); delay(800); // Sarı
  setColor(0, 255, 255); delay(800); // Camgöbeği
  setColor(255, 0, 255); delay(800); // Pembe-mor
  setColor(255, 255, 255); delay(800); // Beyaz
}
