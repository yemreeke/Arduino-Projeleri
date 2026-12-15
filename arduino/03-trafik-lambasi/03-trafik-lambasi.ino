// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Trafik Lambası
// ─────────────────────────────────────────
// Kırmızı, sarı ve yeşil LED ile trafik lambası döngüsü: kırmızı 2 sn,
// sarı 0,3 sn, yeşil 2 sn, sarı 0,3 sn ve başa döner.
//
// Pinler:
//   D2 -> Kırmızı LED
//   D3 -> Sarı LED
//   D4 -> Yeşil LED
//   Her LED 330 ohm dirençle

void setup() {
  pinMode(2,OUTPUT);    // Kırmızı
  pinMode(3,OUTPUT);    // Sarı
  pinMode(4,OUTPUT);    // Yeşil
}

void loop() {
  // Kırmızı yanar, 2 sn bekle
  digitalWrite(2,HIGH);
  digitalWrite(3,LOW);
  digitalWrite(4,LOW);
  delay(2000);
  // Sarı yanar, 0,3 sn bekle
  digitalWrite(2,LOW);
  digitalWrite(3,HIGH);
  digitalWrite(4,LOW);
  delay(300);
  // Yeşil yanar, 2 sn bekle
  digitalWrite(2,LOW);
  digitalWrite(3,LOW);
  digitalWrite(4,HIGH);
  delay(2000);
  // Sarı yanar, sonra kırmızıya döner
  digitalWrite(2,LOW);
  digitalWrite(3,HIGH);
  digitalWrite(4,LOW);
  delay(300);
}
