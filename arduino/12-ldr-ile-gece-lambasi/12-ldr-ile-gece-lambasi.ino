// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Ldr İle Gece Lambası
// ─────────────────────────────────────────
// Ortam karardığında LED'i otomatik yakar. LDR'li gerilim bölücü A0'dan
// okunur; değer 50'nin altına düşünce (karanlık) D13'teki LED yanar,
// aydınlıkta söner.
//
// Pinler:
//   D13 -> LED (330 ohm dirençle)
//   A0 -> LDR ile 10k direncin birleşim noktası
//   LDR diğer ucu 5V, 10k diğer ucu GND

int value;   // Okunan ışık değeri (0-1023)

void setup() {
  pinMode(13, OUTPUT);   // LED çıkışı
}

void loop() {
  value = analogRead(A0);   // Işık seviyesini oku

  // Eşik 50: altındaki değer karanlık sayılır. Hassasiyeti bu sayıyla ayarlayın
  if (value < 50) {
    digitalWrite(13, HIGH);   // Karanlık: LED yanar
  } else {
    digitalWrite(13, LOW);    // Aydınlık: LED söner
  }
}
