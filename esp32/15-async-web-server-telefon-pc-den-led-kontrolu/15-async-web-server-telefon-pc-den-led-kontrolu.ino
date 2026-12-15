// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 Async Web Server (LCD'de IP Göstergeli)
// ─────────────────────────────────────────
// ESP32 asenkron bir web sunucusu çalıştırır. Aynı Wi-Fi ağındaki telefon
// ya da bilgisayardan IP adresine girilip ON/OFF butonlarıyla LED yakılıp
// söndürülür. I2C LCD üst satırda IP adresini, alt satırda LED durumunu
// gösterir.
//
// Pinler:
//   GPIO 5  -> LED (220 ohm dirençle, katot GND)
//   GPIO 21 -> LCD SDA
//   GPIO 22 -> LCD SCL
//   LCD VCC -> VIN (5V), GND -> GND

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

// Wi-Fi bilgileri (Wokwi varsayılanı). Gerçek donanımda kendi ağınızı yazın
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";

// Pin tanımları
#define LED_PIN 5

bool ledState = false;                 // LED açık mı
AsyncWebServer server(80);             // Port 80'de web sunucu
LiquidCrystal_I2C lcd(0x27, 16, 2);    // Adres 0x27, 16x2

// LCD ekranı yeniler: IP ve LED durumu
void updateLcd() {
  lcd.clear();
  lcd.setCursor(0, 0);
  // IP 13 karakterden uzunsa "IP:" atlanır
  String ip = WiFi.localIP().toString();
  if (ip.length() <= 13) lcd.print("IP:");
  lcd.print(ip);
  lcd.setCursor(0, 1);
  lcd.print(ledState ? "LED: ACIK   " : "LED: KAPALI ");
}

// HTML sayfa, flash bellekte (PROGMEM). %STATE% yer tutucusunu processor() doldurur
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="tr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>BlueGrays LED Kontrol</title>
<style>
body{font-family:Arial;text-align:center;padding:20px;background:#1a1a2e;color:#fff}
h1{color:#4ea8de}
.state{font-size:28px;margin:30px}
button{padding:18px 40px;font-size:18px;margin:8px;border:none;border-radius:8px;cursor:pointer;color:#fff}
.on{background:#2ecc71}.off{background:#e74c3c}
</style>
</head>
<body>
<h1>BlueGrays LED Kontrol</h1>
<div class="state">LED: %STATE%</div>
<a href="/on"><button class="on">ON</button></a>
<a href="/off"><button class="off">OFF</button></a>
</body>
</html>
)rawliteral";

// Sayfadaki %STATE% yerine LED durumunu yazar
String processor(const String& var) {
  if (var == "STATE") return ledState ? "ACIK" : "KAPALI";
  return String();
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // V1 varsayılan I2C: SDA=21 SCL=22
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  // Açılış ekranı, 3 sn
  lcd.setCursor(3, 0);
  lcd.print("BlueGrays");
  lcd.setCursor(2, 1);
  lcd.print("WebServer v1");
  delay(3000);
  lcd.clear();

  // Wi-Fi'a bağlan, bağlanana kadar bekle
  lcd.setCursor(0, 0);
  lcd.print("WiFi baglaniyor");
  lcd.setCursor(0, 1);
  lcd.print("Lutfen bekleyin");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  // Adresler: "/" sayfa, "/on" yak, "/off" söndür
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *r) {
    r->send_P(200, "text/html", INDEX_HTML, processor);
  });

  server.on("/on", HTTP_GET, [](AsyncWebServerRequest *r) {
    ledState = true;
    digitalWrite(LED_PIN, HIGH);
    updateLcd();
    r->redirect("/");
  });

  server.on("/off", HTTP_GET, [](AsyncWebServerRequest *r) {
    ledState = false;
    digitalWrite(LED_PIN, LOW);
    updateLcd();
    r->redirect("/");
  });

  // Sunucuyu başlat, LCD'de IP'yi göster
  server.begin();
  updateLcd();
}

void loop() {
  // Asenkron sunucu arka planda çalışır
  delay(100);
}
