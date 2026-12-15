// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 Wi-Fi STA Bağlantısı (LCD Ekranlı)
// ─────────────────────────────────────────
// ESP32 Wi-Fi ağına istemci (STA) olarak bağlanır; IP adresi ve RSSI
// sinyal gücü 16x2 I2C LCD'de 3 sn'de bir sırayla gösterilir. Bağlantı
// koparsa 30 sn'de bir yeniden denenir. Dahili LED bağlantı durumunu
// gösterir.
//
// Pinler:
//   GPIO 2  -> Dahili LED (bağlantı durumu)
//   GPIO 21 -> LCD SDA, GPIO 22 -> LCD SCL
//   LCD VCC -> 5V (VIN), GND -> GND

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>

// Wi-Fi bilgileri. Sketch klasöründe secrets.h varsa (WIFI_SSID ve WIFI_PASS tanımlı) o kullanılır,
// Git'e eklemeyin. Yoksa Wokwi varsayılanı geçerlidir; gerçek donanım için kendi SSID ve şifrenizi
// yazın!
#if __has_include("secrets.h")
#include "secrets.h"
#else
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";   // Wokwi-GUEST şifresizdir
#endif

// Pin ve süre ayarları
#define LED_PIN              2          // DevKit dahili LED
#define WIFI_TIMEOUT_MS      15000      // İlk bağlantı zaman aşımı
#define WIFI_RECOVER_MS      30000      // Yeniden bağlanma aralığı
#define SCREEN_SWITCH_MS     3000       // Ekran değişim süresi

LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long lastReconnect = 0;      // Son yeniden deneme (ms)
unsigned long lastScreenSwitch = 0;   // Son ekran değişimi (ms)
bool showIpScreen = true;             // IP ekranı mı, RSSI mi

// RSSI -> sinyal kalitesi
const char* rssiQuality(int rssi) {
  if (rssi >= -55) return "Mukemmel";
  if (rssi >= -65) return "Iyi";
  if (rssi >= -75) return "Orta";
  if (rssi >= -85) return "Zayif";
  return "Cok zayif";
}

// Ekran: bağlanılıyor
void showConnecting() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Baglaniliyor...");
  lcd.setCursor(0, 1);
  lcd.print("Lutfen bekleyin");
}

// Ekran: bağlantı yok
void showDisconnected() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Baglanti yok");
  lcd.setCursor(0, 1);
  lcd.print("Tekrar denenecek");
}

// Ekran: IP adresi
void showIpInfo() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IP:");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());
}

// Ekran: RSSI (dBm) ve sinyal kalitesi
void showRssiInfo() {
  int rssi = WiFi.RSSI();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("RSSI:");
  lcd.print(rssi);
  lcd.print(" dBm");
  lcd.setCursor(0, 1);
  lcd.print(rssiQuality(rssi));
}

// STA modunda bağlanır, en fazla WIFI_TIMEOUT_MS bekler; bağlıysa true döner
bool connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);   // Güç tasarrufu kapalı
  WiFi.setHostname("bluegrays-esp32");
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < WIFI_TIMEOUT_MS) {
    delay(500);
  }
  return WiFi.status() == WL_CONNECTED;
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // DevKit V1 varsayılan I2C pinleri: SDA=21, SCL=22
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  // Açılış ekranı 3 sn
  lcd.setCursor(3, 0);
  lcd.print("BlueGrays");
  lcd.setCursor(2, 1);
  lcd.print("Wi-Fi STA v1");
  delay(3000);

  // Bağlanırsa LED yanar ve IP gösterilir
  showConnecting();
  if (connectWiFi()) {
    digitalWrite(LED_PIN, HIGH);
    showIpInfo();
    lastScreenSwitch = millis();
  } else {
    showDisconnected();
  }
}

void loop() {
  // Bağlantı yoksa LED yanıp söner ve 30 sn'de bir yeniden bağlanma denenir
  if (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_PIN, (millis() / 500) % 2);
    if (millis() - lastReconnect > WIFI_RECOVER_MS) {
      showConnecting();
      WiFi.disconnect();
      WiFi.reconnect();
      lastReconnect = millis();
      delay(3000);
      if (WiFi.status() == WL_CONNECTED) {
        digitalWrite(LED_PIN, HIGH);
        showIpInfo();
        lastScreenSwitch = millis();
      } else {
        showDisconnected();
      }
    }
    return;
  }

  // Bağlı: LED sürekli yanar (setAutoReconnect bağlantıyı kendisi de geri getirebilir)
  digitalWrite(LED_PIN, HIGH);

  // Bağlıyken IP ve RSSI ekranları arasında geç
  if (millis() - lastScreenSwitch > SCREEN_SWITCH_MS) {
    lastScreenSwitch = millis();
    showIpScreen = !showIpScreen;
    if (showIpScreen) showIpInfo();
    else showRssiInfo();
  }

  delay(50);
}
