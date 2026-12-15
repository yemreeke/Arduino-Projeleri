// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   2 Adet Led Yakma
// ─────────────────────────────────────────
// İki LED'i 200 ms aralıklarla sırayla yakar (flip-flop efekti). Birden
// fazla çıkış pinini kontrol etmeyi gösterir.
//
// Pinler:
//   D8 -> 1. LED (220 ohm dirençle)
//   D9 -> 2. LED (220 ohm dirençle)

void setup() {
  pinMode(8,OUTPUT);     // 1. LED çıkışı
  pinMode(9,OUTPUT);     // 2. LED çıkışı
}

void loop() {
  // 1. LED yanar, 2. LED söner
  digitalWrite(8,HIGH);
  digitalWrite(9,LOW);
  delay(200);
  // Yer değiştir: 1. LED söner, 2. LED yanar
  digitalWrite(8,LOW);
  digitalWrite(9,HIGH);
  delay(200);
}
