// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Led Yakma
// ─────────────────────────────────────────
// Tek bir LED'i 1000 ms aralıklarla yakıp söndürür. digitalWrite ve delay
// fonksiyonlarının temel kullanımını gösterir.
//
// Pinler:
//   D9 -> LED (220 ohm dirençle)

void setup() {
  pinMode(9,OUTPUT);     // LED pini çıkış
}

void loop() {
  digitalWrite(9,HIGH);  // LED'i yak
  delay(1000);           // 1000 ms bekle (1 sn)
  digitalWrite(9,LOW);   // LED'i söndür
  delay(1000);
}
