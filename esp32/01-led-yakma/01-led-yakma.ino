// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 ile LED Yakma
// ─────────────────────────────────────────
// ESP32'nin GPIO 5 pinine bağlı LED'i 500 ms aralıklarla yakıp söndürür.
// Arduino'daki klasik blink projesinin ESP32 sürümü; yalnız pin numarası
// değişir.
//
// Pinler:
//   GPIO 5 -> Kırmızı LED (220 ohm dirençle)
//   GND    -> LED'in kısa bacağı (katot)

void setup() {
  pinMode(5, OUTPUT);     // LED pini çıkış
}

void loop() {
  digitalWrite(5, HIGH);  // LED'i yak
  delay(500);             // 0.5 sn bekle
  digitalWrite(5, LOW);   // LED'i söndür
  delay(500);
}
