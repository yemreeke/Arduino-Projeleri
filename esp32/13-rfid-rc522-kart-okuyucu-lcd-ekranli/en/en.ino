// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 RFID RC522 Card Reader (with LCD)
// ─────────────────────────────────────────
// Reads the RC522 RFID module over SPI; the UID of a scanned card is shown
// in HEX on the 16x2 I2C LCD for 3 s, then the "scan a card" screen
// returns.
//
// Pins:
//   GPIO 5  -> RC522 SDA (SS)
//   GPIO 18 -> RC522 SCK, GPIO 19 -> RC522 MISO, GPIO 23 -> RC522 MOSI
//   GPIO 27 -> RC522 RST
//   GPIO 21 -> LCD SDA, GPIO 22 -> LCD SCL
//   RC522 3.3V -> RC522 3.3V -> 3V3, IRQ is left unconnected
//   LCD VCC -> LCD VCC -> 5V (VIN), all GNDs common

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>

// Pin definitions
const int RST_PIN = 27;   // RC522 RST
const int SS_PIN  = 5;    // RC522 SDA (SS)

// SPI pins are the VSPI default
MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);   // LCD addr 0x27 or 0x3F

unsigned long lastScan = 0;                 // Last scan time (ms)
const unsigned long DISPLAY_HOLD = 3000;    // UID display time (ms)
bool showingCard = false;                   // Is a UID on the screen

// Waiting screen
void showWaitMessage() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scan a card");
  lcd.setCursor(0, 1);
  lcd.print("Waiting...");
}

void setup() {
  Wire.begin(21, 22);   // I2C: SDA=21, SCL=22
  lcd.init();
  lcd.backlight();

  // Splash screen 3 s
  lcd.setCursor(3, 0);
  lcd.print("BlueGrays");
  lcd.setCursor(3, 1);
  lcd.print("RFID v1.0");
  delay(3000);

  // Start SPI and the RC522
  SPI.begin();
  rfid.PCD_Init();
  delay(50);

  showWaitMessage();
}

void loop() {
  // When the time is up, go back to the waiting screen
  if (showingCard && millis() - lastScan > DISPLAY_HOLD) {
    showWaitMessage();
    showingCard = false;
  }

  // Leave if there is no new card or it cannot be read
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }

  // Print the UID in HEX, e.g. 0A:1B:2C:3D
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Card UID:");
  lcd.setCursor(0, 1);
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) lcd.print("0");
    lcd.print(rfid.uid.uidByte[i], HEX);
    // No separator for a 7-byte UID: 14 chars fit the line
    if (rfid.uid.size <= 5 && i < rfid.uid.size - 1) lcd.print(":");
  }

  lastScan = millis();
  showingCard = true;

  // Halt the card and stop encryption
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
