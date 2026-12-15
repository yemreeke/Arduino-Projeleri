// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Polis Çakar
// ─────────────────────────────────────────
// Kırmızı ve mavi LED sırayla 3'er kez hızlıca yanıp söner, polis çakarı
// efekti oluşur. for döngüsü ve zamanlama kontrolünü gösterir.
//
// Pinler:
//   D2 -> Kırmızı LED
//   D3 -> Mavi LED
//   Her LED 330 ohm dirençle

// Yanıp sönme süresi (ms). Küçük değer daha hızlı çakar
int delayTime = 60;

void setup() {
  pinMode(2,OUTPUT);  // Kırmızı
  pinMode(3,OUTPUT);  // Mavi
}

void loop() {
  // Kırmızı LED 3 kez yanıp söner
  for(int i=0;i<3;i++){
    digitalWrite(2,HIGH);
    delay(delayTime);
    digitalWrite(2,LOW);
    delay(delayTime);
  }

  // Mavi LED 3 kez yanıp söner
  for(int i=0;i<3;i++){
    digitalWrite(3,HIGH);
    delay(delayTime);
    digitalWrite(3,LOW);
    delay(delayTime);
  }
}
