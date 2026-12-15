// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   HC-SR04 Mesafe Ölçme (Serial Ekran)
// ─────────────────────────────────────────
// HC-SR04 ultrasonik sensörle mesafeyi ölçer ve 3-100 cm arasındaki
// sonuçları 0.5 sn'de bir Serial Monitor'e cm olarak yazar.
//
// Pinler:
//   D7 -> HC-SR04 Trig
//   D6 -> HC-SR04 Echo
//   HC-SR04 VCC 5V'a, GND GND'ye

int echoPin = 6;        // Yankı girişi
int trigPin = 7;        // Tetik çıkışı
int maxDistance = 100;  // Gösterilen en büyük mesafe (cm)
int minDistance = 3;    // Gösterilen en küçük mesafe (cm)

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  // 10 us tetik darbesi ses dalgasını gönderir
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Echo'nun HIGH kalma süresi (us) gidiş-dönüş süresidir. Ses 0.034 cm/us hızla gider; yol ikiye
  // bölünerek mesafe bulunur
  unsigned long duration = pulseIn(echoPin, HIGH);
  double totalPath = (double)duration * 0.034;
  int distance = totalPath / 2;

  // Yalnız geçerli aralıkta yaz
  if (distance > minDistance && distance < maxDistance) {
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println("cm");
  }

  delay(500);   // 0.5 sn bekle
}
