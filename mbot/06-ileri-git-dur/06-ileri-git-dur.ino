// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile İleri Git ve Dur: Motorlarla İlk Hareket
// ─────────────────────────────────────────
// mBot'un kartındaki butona basınca robot bir saniye bekler, iki saniye
// düz ileri gider ve durur. Her basışta aynı hareketi yeniden yapar. Ek
// parça gerekmez.
//
// Pinler:
//   M1 (D6, D7) -> Sol motor
//   M2 (D5, D4) -> Sağ motor
//   A7 -> Kart üstü buton

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Kart üstü buton

// ============ AYARLAR ============
const int SPEED = 150;                    // Motor hızı, 0-255
const unsigned long DRIVE_MS = 2000;      // İleri gitme süresi (ms)
const unsigned long START_DELAY_MS = 1000; // Butondan sonra bekleme (ms)
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek
const unsigned long POLL_MS = 20;         // Butona bakma aralığı (ms)

MeDCMotor motorLeft(M1);                  // Sol motor
MeDCMotor motorRight(M2);                 // Sağ motor

// Butona basılıysa true döner. Buton A7'yi GND'ye çeker, bu yüzden basılıyken okunan değer
// küçüktür.
bool isPressed() {
  return analogRead(PIN_BUTTON) < PRESS_LIMIT;
}

// Robotu düz ileri sürer. Motorlar gövdeye ayna gibi takılıdır; bu yüzden sol motor eksi, sağ motor
// artı hızla döner.
void forward(int speed) {
  motorLeft.run(-speed);
  motorRight.run(speed);
}

// İki motoru da durdurur.
void stopMotors() {
  motorLeft.stop();
  motorRight.stop();
}

void setup() {
  stopMotors();                           // Motorlar durarak başlasın
}

void loop() {
  // Butona basılmadıysa hiçbir şey yapma, biraz sonra yeniden bak.
  if (!isPressed()) {
    delay(POLL_MS);
    return;
  }
  delay(START_DELAY_MS);                  // Elini çekmen için zaman
  forward(SPEED);
  delay(DRIVE_MS);
  stopMotors();
}
