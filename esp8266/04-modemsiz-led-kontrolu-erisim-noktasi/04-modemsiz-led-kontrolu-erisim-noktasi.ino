// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Modemsiz LED Kontrolü: NodeMCU Kendi Wi-Fi Ağını Kurar (Erişim Noktası)
// ─────────────────────────────────────────
// NodeMCU kendi Wi-Fi ağını kurar (erişim noktası); modem ya da internet
// gerekmez. Telefonu bu ağa bağlayıp tarayıcıda 192.168.4.1 adresini
// açınca LED'i açıp kapatır, parlaklığını üç kademede ayarlarsın. Sayfa
// karta bağlı cihaz sayısını da gösterir.
//
// Pinler:
//   D1 (GPIO5) -> 220 ohm direnç -> LED anot (uzun bacak)
//   GND        -> LED katot (kısa bacak)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ ERİŞİM NOKTASI ============
// Kartın kuracağı ağın adı ve şifresi. Şifre bir ÖRNEKTİR: kendi şifreni yaz, en az 8 karakter
// olmalı.
const char *const AP_SSID = "BlueGrays-LED";
const char *const AP_PASSWORD = "12345678";

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; LED için D1 gibi serbest bir pin seçtik.
const uint8_t PIN_LED = D1;               // GPIO5

// ============ PARLAKLIK ============
// analogWrite değerleri: 0 sönük, 255 tam parlak. Göz kısık ışıktaki farkı daha kolay seçer; bu
// yüzden düşük ve orta kademe küçük sayılardır.
const uint8_t LEVEL_LOW = 25;
const uint8_t LEVEL_MID = 100;
const uint8_t LEVEL_FULL = 255;

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Modemsiz LED";
const char TEXT_LED_ON[] = "LED yanıyor";
const char TEXT_LED_OFF[] = "LED sönük";
const char TEXT_TURN_ON[] = "AÇ";
const char TEXT_TURN_OFF[] = "KAPAT";
const char TEXT_BRIGHTNESS[] = "Parlaklık";
const char TEXT_LOW[] = "Düşük";
const char TEXT_MID[] = "Orta";
const char TEXT_FULL[] = "Tam";
const char TEXT_DEVICES[] = "Bağlı cihaz";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik, 5 saniyede bir
// kendini yenileme ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta http-equiv="refresh" content="5;url=/"><title>ESP8266 LED</title>
<style>
body{margin:0;padding:32px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 8px}
p{font-size:20px;color:#94a3b8;margin:0 0 24px}
a{display:block;max-width:300px;margin:0 auto 32px;padding:40px 0;border-radius:28px;
background:#334155;color:#f8fafc;font-size:32px;font-weight:bold;text-decoration:none}
a.on{background:#facc15;color:#1f2937}
div{display:flex;max-width:308px;margin:0 auto 32px}
div a{flex:1;margin:0 4px;padding:18px 0;border-radius:16px;font-size:17px}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
bool ledOn = false;
uint8_t level = LEVEL_FULL;               // Seçili parlaklık
uint8_t deviceCount = 0;                  // Karta bağlı cihaz sayısı

// LED'i seçili parlaklıkta yakar ya da söndürür ve durumu Seri Port'a yazar. analogWrite pini çok
// hızlı açıp kapatır (PWM): sayı büyüdükçe LED daha parlak yanar.
void setLed(bool on) {
  ledOn = on;
  analogWrite(PIN_LED, on ? level : 0);
  if (on) {
    Serial.print("LED yandi, parlaklik: ");
    Serial.println(level);
  } else {
    Serial.println("LED sondu");
  }
}

// Sayfaya bir parlaklık düğmesi ekler; LED yanarken seçili kademe sarı görünür.
void addLevelButton(String &html, const char *address, const char *text, uint8_t value) {
  html += (ledOn && level == value) ? "<a class=\"on\" href=\"" : "<a href=\"";
  html += address;
  html += "\">";
  html += text;
  html += "</a>";
}

// Sayfayı o anki duruma göre kurar ve tarayıcıya gönderir: aç kapat düğmesi, üç parlaklık düğmesi
// ve karta bağlı cihaz sayısı.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p>";
  html += ledOn ? TEXT_LED_ON : TEXT_LED_OFF;
  html += "</p>";
  html += ledOn ? "<a class=\"on\" href=\"/off\">" : "<a href=\"/on\">";
  html += ledOn ? TEXT_TURN_OFF : TEXT_TURN_ON;
  html += "</a><p>";
  html += TEXT_BRIGHTNESS;
  html += "</p><div>";
  addLevelButton(html, "/low", TEXT_LOW, LEVEL_LOW);
  addLevelButton(html, "/mid", TEXT_MID, LEVEL_MID);
  addLevelButton(html, "/full", TEXT_FULL, LEVEL_FULL);
  html += "</div><p>";
  html += TEXT_DEVICES;
  html += ": ";
  html += deviceCount;
  html += "</p></body></html>";
  // Tarayıcı sayfanın kopyasını saklamasın; her dokunuş karta ulaşmalı.
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// Her adresin kendi fonksiyonu var; tarayıcı o adresi isteyince çalışır.
void handleRoot() {
  sendPage();
}

void handleOn() {
  setLed(true);
  sendPage();
}

void handleOff() {
  setLed(false);
  sendPage();
}

// Parlaklık seçilince LED de yanar.
void setLevel(uint8_t value) {
  level = value;
  setLed(true);
  sendPage();
}

void handleLow() {
  setLevel(LEVEL_LOW);
}

void handleMid() {
  setLevel(LEVEL_MID);
}

void handleFull() {
  setLevel(LEVEL_FULL);
}

void handleNotFound() {
  server.send(404, "text/plain; charset=utf-8", TEXT_NOT_FOUND);
}

// Bir cihaz ağa katılınca ya da ayrılınca yeni sayıyı Seri Port'a yazar.
void checkDevices() {
  uint8_t count = WiFi.softAPgetStationNum();
  if (count != deviceCount) {
    deviceCount = count;
    Serial.print("Bagli cihaz: ");
    Serial.println(deviceCount);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);             // LED sönük başlasın
  analogWriteRange(255);                  // Parlaklık aralığı 0-255
  Serial.println();
  Serial.println("Modemsiz LED kontrolu");
  if (strcmp(AP_PASSWORD, "12345678") == 0) {
    Serial.println("Ornek sifre duruyor, degistir");
  }
  // Kart kendi ağını kurar, modem gerekmez. Şifre 8 karakterden kısaysa softAP false döndürür.
  WiFi.mode(WIFI_AP);
  if (WiFi.softAP(AP_SSID, AP_PASSWORD)) {
    Serial.print("Ag kuruldu, telefonu bagla: ");
    Serial.println(AP_SSID);
    Serial.print("Tarayicida ac: ");
    Serial.print("http://");
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println("Ag kurulamadi");
    Serial.println("Sifre en az 8 karakter olmali");
  }

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.on("/low", handleLow);
  server.on("/mid", handleMid);
  server.on("/full", handleFull);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop hiç beklemez: uzun bir delay sayfayı dondurur ve Wi-Fi'yi koparabilir.
void loop() {
  checkDevices();
  server.handleClient();                  // Bekleyen isteği işler
}
