// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Işıktan Kaçan Robot: Gece Kuşu
// ─────────────────────────────────────────
// Gece kuşu robot: butona basınca mBot karanlıkta bekler. Önüne bir el
// feneri tutulup ışık artınca arkasını döner ve ışık azalana kadar kaçar,
// sonra durup yeniden ışığa döner ve bekler. Ek parça gerekmez; karanlık
// bir odada el feneriyle dene.
//
// Pinler:
//   M1 (D6, D7) -> Sol motor
//   M2 (D5, D4) -> Sağ motor
//   A6 (PORT_6) -> Kart üstü ışık sensörü
//   A7 -> Kart üstü buton

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Kart üstü buton

// ============ AYARLAR ============
const int BRIGHT = 450;                   // Bundan aydınlık: kaç
const int DARK = 300;                     // Bundan karanlık: güvende, dur
const int TURN_SPEED = 120;               // Dönüş hızı, 0-255
const unsigned long HALF_TURN_MS = 760;   // Yarım tur süresi (ms)
const int DRIVE_SPEED = 150;              // Düz gidiş hızı, 0-255
const unsigned long MAX_RUN_MS = 4000;    // En uzun kaçış (ms)
const unsigned long READ_MS = 50;         // Ölçüm aralığı (ms)
const unsigned long START_DELAY_MS = 1000; // Butondan sonra bekleme (ms)
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek
const unsigned long POLL_MS = 20;         // Butona bakma aralığı (ms)

MeDCMotor motorLeft(M1);                  // Sol motor
MeDCMotor motorRight(M2);                 // Sağ motor
MeLightSensor lightSensor(PORT_6);
bool running = false;                     // Robot nöbette mi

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

// Robotu olduğu yerde sağa yarım tur çevirir ve durdurur: ön taraf arkaya döner.
void turnAround() {
  motorLeft.run(-TURN_SPEED);
  motorRight.run(-TURN_SPEED);
  delay(HALF_TURN_MS);
  stopMotors();
}

void setup() {
  stopMotors();                           // Motorlar durarak başlasın
}

void loop() {
  if (!running) {
    // Butona basılmadıysa hiçbir şey yapma, biraz sonra yeniden bak.
    if (!isPressed()) {
      delay(POLL_MS);
      return;
    }
    delay(START_DELAY_MS);                // Elini çekmen için zaman
    running = true;
  }
  // Işık BRIGHT sınırını geçerse arkanı dön ve kaç. Kaçış ışık DARK sınırının altına inince ya da
  // süre dolunca biter. İki ayrı sınır, robotun tek bir değerin çevresinde gidip gelmesini önler.
  if (lightSensor.read() > BRIGHT) {
    turnAround();
    forward(DRIVE_SPEED);
    unsigned long start = millis();
    while (lightSensor.read() > DARK && millis() - start < MAX_RUN_MS) {
      delay(READ_MS);
    }
    stopMotors();
    turnAround();                         // Yeniden ışığa bak
  }
  delay(READ_MS);
}
