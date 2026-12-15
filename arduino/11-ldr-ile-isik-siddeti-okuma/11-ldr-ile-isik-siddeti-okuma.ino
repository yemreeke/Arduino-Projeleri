// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Ldr İle Işık Şiddeti Okuma
// ─────────────────────────────────────────
// LDR ve 10k dirençten oluşan gerilim bölücü ile ortam ışığını A0'dan okur
// ve 0-1023 değerini 0.5 sn'de bir Serial Monitor'e yazar. Işık arttıkça
// okunan değer büyür.
//
// Pinler:
//   A0 -> LDR ile 10k direncin birleşim noktası
//   LDR diğer ucu 5V, 10k diğer ucu GND

int value;   // Okunan ışık değeri (0-1023)

void setup() {
  Serial.begin(9600);   // Seri haberleşme 9600 baud
}

void loop() {
  value = analogRead(A0);   // LDR gerilimini oku
  Serial.print("Value: ");
  Serial.println(value);
  delay(500);               // 0.5 sn bekle
}
