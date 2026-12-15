// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 LCD'ye Telefondan Mesaj: Yazdığın Metin 16x2 I2C Ekranda Belirsin
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve tek kutulu bir sayfa sunar. Telefonda
// kartın IP adresini aç, kutuya en fazla 32 karakter yaz ve gönder: mesaj
// 16x2 I2C LCD ekranda iki satıra bölünerek anında belirir. Bağlanınca LCD
// kartın adresini gösterir.
//
// Pinler:
//   D1 (GPIO5)  -> LCD SCL
//   D2 (GPIO4)  -> LCD SDA
//   VIN (5 V)   -> LCD VCC
//   GND         -> LCD GND

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// LCD'nin arkasındaki küçük kart I2C hattıyla iki kablodan konuşur: SDA veri, SCL saat sinyali. LCD
// 5 V ister, bu yüzden VIN'e bağlanır.
const uint8_t PIN_SDA = D2;               // GPIO4
const uint8_t PIN_SCL = D1;               // GPIO5

// ============ LCD ============
// Bu kartların çoğu 0x27 adresindedir; bazıları 0x3F. Ekran boş kalırsa diğerini dene.
const uint8_t LCD_ADDRESS = 0x27;
const int LCD_COLUMNS = 16;
const int LCD_ROWS = 2;
const int MESSAGE_MAX = LCD_COLUMNS * LCD_ROWS;

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Ekrana Mesaj";
const char TEXT_SEND[] = "Gönder";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:24px;margin:0 0 22px}
pre{display:inline-block;margin:0 0 22px;padding:12px 16px;background:#1e3a8a;color:#e0f2fe;
font-size:20px;border-radius:8px;text-align:left}
input{width:100%;max-width:320px;font-size:20px;padding:12px;border-radius:10px;border:0}
button{margin-top:14px;font-size:20px;padding:12px 32px;border:0;border-radius:10px;
background:#34d399;color:#0f172a}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);
bool lcdFound = false;
String message = "";
bool wifiUp = false;
bool hintDone = false;

// LCD yalnız düz Latin harflerini bilir. Telefondan gelen metinde ASCII dışındaki her harf
// (UTF-8'de birkaç bayt) tek bir soru işaretine çevrilir; metin en fazla 32 karakter olur.
String cleanText(const String &text) {
  String result = "";
  for (unsigned int i = 0; i < text.length() && (int)result.length() < MESSAGE_MAX; i++) {
    uint8_t c = text.charAt(i);
    if (c >= 32 && c <= 126) {
      result += (char)c;
    } else if (c >= 0xC0) {
      result += '?';                      // UTF-8 harfinin ilk baytı
    }
  }
  return result;
}

// Mesajı iki satıra böler: ilk 16 karakter üst satıra, sonraki 16 alt satıra.
void showMessage() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(message.substring(0, LCD_COLUMNS));
  lcd.setCursor(0, 1);
  lcd.print(message.substring(LCD_COLUMNS));
}

// Sayfayı kurar: başlığı, LCD'deki mesajın iki satırlık önizlemesini ve gönderme kutusunu.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><pre>";
  html += message.substring(0, LCD_COLUMNS);
  html += "\n";
  html += message.substring(LCD_COLUMNS);
  html += "</pre><form action=\"/msg\" method=\"post\"><input name=\"t\" maxlength=\"32\" autocomplete=\"off\">";
  html += "<br><button>";
  html += TEXT_SEND;
  html += "</button></form></body></html>";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// Her adresin kendi fonksiyonu var; tarayıcı o adresi isteyince çalışır.
void handleRoot() {
  sendPage();
}

// Formun gönderdiği metin t alanında gelir. Temizlenir, LCD'ye yazılır; tarayıcı 303 ile ana
// sayfaya döner, sayfa yenilenince form yeniden gönderilmez.
void handleMessage() {
  if (server.hasArg("t")) {
    message = cleanText(server.arg("t"));
    showMessage();
    Serial.print("Mesaj: ");
    Serial.println(message);
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleNotFound() {
  server.send(404, "text/plain; charset=utf-8", TEXT_NOT_FOUND);
}

// Bağlantıyı izler: bağlanınca IP adresini Seri Port'a ve LCD'ye yazar, kopunca haber verir.
// ESP8266 kopan ağa kendiliğinden yeniden bağlanır.
void checkWifi() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (up && !wifiUp) {
    hintDone = true;
    Serial.println("Wi-Fi baglandi");
    Serial.print("Tarayicida ac: ");
    Serial.print("http://");
    Serial.println(WiFi.localIP());
    if (message.length() == 0) {
      lcd.clear();
      lcd.print("http://");
      lcd.setCursor(0, 1);
      lcd.print(WiFi.localIP());
    }
  } else if (!up && wifiUp) {
    Serial.println("Wi-Fi koptu. Yeniden baglaniyor");
  }
  wifiUp = up;

  if (!up && !hintDone && millis() > WIFI_HINT_MS) {
    hintDone = true;
    Serial.println("Wi-Fi'ye baglanamadi");
    Serial.println("Ag adini ve sifreyi kontrol et");
    Serial.println("ESP8266 yalniz 2.4 GHz aglari gorur");
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Telefondan ekrana");
  // I2C hattını başlatır ve LCD'nin adresine seslenir: cevap gelirse ekran bağlıdır.
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.beginTransmission(LCD_ADDRESS);
  lcdFound = Wire.endTransmission() == 0;
  if (!lcdFound) {
    Serial.println("Ekran bulunamadi. SDA ve SCL kablolarini kontrol et");
  }
  lcd.init();
  lcd.backlight();
  lcd.print("Wi-Fi...");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Koda Wi-Fi adini ve sifresini yaz");
  }
  Serial.println("Wi-Fi'ye baglaniyor");
  // Kart kendi ağını kurmaz, ev ağına bağlanır
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/msg", HTTP_POST, handleMessage);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop hiç beklemez: uzun bir delay sayfayı dondurur ve Wi-Fi'yi koparabilir.
void loop() {
  checkWifi();
  server.handleClient();                  // Bekleyen isteği işler
}
