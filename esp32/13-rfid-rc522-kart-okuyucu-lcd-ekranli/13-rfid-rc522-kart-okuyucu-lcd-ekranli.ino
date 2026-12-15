// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 RFID RC522 Kart Okuyucu (LCD Ekranlı)
// ─────────────────────────────────────────
// RC522 RFID modülü SPI ile okunur; okutulan kartın UID'si 16x2 I2C LCD'de
// HEX olarak 3 sn gösterilir, sonra "Kart okutun" ekranına dönülür.
//
// Pinler:
//   GPIO 5  -> RC522 SDA (SS)
//   GPIO 18 -> RC522 SCK, GPIO 19 -> RC522 MISO, GPIO 23 -> RC522 MOSI
//   GPIO 27 -> RC522 RST
//   GPIO 21 -> LCD SDA, GPIO 22 -> LCD SCL
//   RC522 3.3V -> 3V3, IRQ boş kalır
//   LCD VCC -> 5V (VIN), tüm GND'ler ortak

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>

// Pin tanımları
const int RST_PIN = 27;   // RC522 RST
const int SS_PIN  = 5;    // RC522 SDA (SS)

// SPI pinleri VSPI varsayılanı: SCK 18, MISO 19, MOSI 23
MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);   // LCD adresi 0x27, bazen 0x3F

unsigned long lastScan = 0;                 // Son okuma zamanı (ms)
const unsigned long DISPLAY_HOLD = 3000;    // UID ekranda kalma süresi (ms)
bool showingCard = false;                   // Ekranda UID var mı

// Bekleme ekranı
void showWaitMessage() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Kart okutun");
  lcd.setCursor(0, 1);
  lcd.print("Bekleniyor...");
}

void setup() {
  Wire.begin(21, 22);   // I2C: SDA=21, SCL=22
  lcd.init();
  lcd.backlight();

  // Açılış ekranı 3 sn
  lcd.setCursor(3, 0);
  lcd.print("BlueGrays");
  lcd.setCursor(3, 1);
  lcd.print("RFID v1.0");
  delay(3000);

  // SPI ve RC522'yi başlat
  SPI.begin();
  rfid.PCD_Init();
  delay(50);

  showWaitMessage();
}

void loop() {
  // Süre dolunca bekleme ekranına dön
  if (showingCard && millis() - lastScan > DISPLAY_HOLD) {
    showWaitMessage();
    showingCard = false;
  }

  // Yeni kart yoksa ya da okunamadıysa çık
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }

  // UID'yi HEX olarak yaz, örnek 0A:1B:2C:3D
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Kart UID:");
  lcd.setCursor(0, 1);
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) lcd.print("0");
    lcd.print(rfid.uid.uidByte[i], HEX);
    // 7 baytlık UID'de ayırıcı yok: 14 karakter satıra sığar
    if (rfid.uid.size <= 5 && i < rfid.uid.size - 1) lcd.print(":");
  }

  lastScan = millis();
  showingCard = true;

  // Kartı beklemeye al, şifrelemeyi bitir
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
