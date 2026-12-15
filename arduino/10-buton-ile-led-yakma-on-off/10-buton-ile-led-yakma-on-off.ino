// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Buton İle Led Yakma (On Off)
// ─────────────────────────────────────────
// Her buton basışında LED'in durumu bir kez değişir (aç/kapa, toggle). Kod
// yalnız basıldığı anı (LOW -> HIGH) yakalar; basılı tutmak LED'i yanıp
// söndürmez. 50 ms bekleme buton sıçramasını yok sayar.
//
// Pinler:
//   D13 -> Buton, diğer ucu 5V
//   D13 -> 10k direnç -> GND (pull-down)
//   D7  -> LED (330 ohm dirençle)

int ledState = 0;     // LED durumu: 0 = sönük, 1 = yanık
int lastButton = 0;   // Önceki buton okuması

void setup() {
  pinMode(13, INPUT);   // Buton girişi (harici pull-down)
  pinMode(7, OUTPUT);   // LED çıkışı
}

void loop() {
  int button = digitalRead(13);   // Butonu oku
  if (button != lastButton) {     // Buton durumu değişti
    if (button == 1) {            // Yalnız basıldığı an (LOW -> HIGH)
      ledState = !ledState;       // Durumu tersine çevir
      digitalWrite(7, ledState);
    }
    delay(50);                    // Sıçramayı atlamak için kısa bekleme
    lastButton = button;          // Bu okumayı sakla
  }
}
