// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Buzzer İle Frekans Ayarı
// ─────────────────────────────────────────
// Dört butonla buzzer kontrol edilir: Aç, Kapat, Frekans + ve Frekans -.
// Aç'a basınca buzzer seçili frekansta çalar. + ve - butonları frekansı
// her basışta 50 Hz değiştirir (başlangıç 300 Hz); frekans 50-5000 Hz
// arasında kalır.
//
// Pinler:
//   D8 -> Buzzer + (diğer bacak GND)
//   D7 -> Aç butonu
//   D6 -> Kapat butonu
//   D5 -> Frekans + butonu
//   D4 -> Frekans - butonu
//   Buton diğer ucu 5V, pin 220 ohm ile GND'ye

int buzzerPin = 8;     // Buzzer çıkış pini
int btnOn = 7;         // Aç butonu
int btnOff = 6;        // Kapat butonu
int btnIncrease = 5;   // Frekans + butonu
int btnDecrease = 4;   // Frekans - butonu
int frequency = 300;   // Başlangıç frekansı (Hz)
int state = 0;         // 1 = ses açık, 0 = kapalı

void setup() {
  // Butonlar giriş, harici pull-down ile
  pinMode(btnOn, INPUT);
  pinMode(btnOff, INPUT);
  pinMode(btnIncrease, INPUT);
  pinMode(btnDecrease, INPUT);
}

void loop() {
  if (digitalRead(btnOn)) {          // Aç: sesi başlat
    state = 1;
  }

  if (digitalRead(btnOff)) {         // Kapat: sesi durdur
    state = 0;
  }

  if (digitalRead(btnIncrease)) {    // Frekansı 50 Hz artır
    frequency = frequency + 50;
    delay(100);                      // Basılı tutunca yavaş artsın
  }

  if (digitalRead(btnDecrease)) {    // Frekansı 50 Hz azalt
    frequency = frequency - 50;
    delay(100);
  }

  frequency = constrain(frequency, 50, 5000);   // 50-5000 Hz arasında tut

  // Duruma göre buzzer'ı çalıştır ya da sustur
  if (state == 1) {
    tone(buzzerPin, frequency);
  } else {
    noTone(buzzerPin);
  }
}
