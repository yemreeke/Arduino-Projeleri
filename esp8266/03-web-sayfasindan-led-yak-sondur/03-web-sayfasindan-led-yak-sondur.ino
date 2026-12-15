// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Sayfasından LED Yak Söndür: NodeMCU ile Telefondan Wi-Fi Kontrol
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve küçük bir web sayfası sunar. Aynı ağa
// bağlı telefonun tarayıcısında kartın IP adresini açınca büyük bir düğme
// görürsün; düğmeye her dokunduğunda breadboard'daki LED yanar ya da
// söner. IP adresi Seri Port Ekranı'na (115200) yazılır.
//
// Pinler:
//   D1 (GPIO5) -> 220 ohm direnç -> LED anot (uzun bacak)
//   GND        -> LED katot (kısa bacak)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; LED için D1 gibi serbest bir pin seçtik.
const uint8_t PIN_LED = D1;               // GPIO5

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "LED Kontrol";
const char TEXT_LED_ON[] = "LED yanıyor";
const char TEXT_LED_OFF[] = "LED sönük";
const char TEXT_TURN_ON[] = "YAK";
const char TEXT_TURN_OFF[] = "SÖNDÜR";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266 LED</title>
<style>
body{margin:0;padding:40px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 8px}
p{font-size:20px;color:#94a3b8;margin:0 0 40px}
a{display:block;max-width:300px;margin:0 auto;padding:48px 0;border-radius:28px;background:#334155;
color:#f8fafc;font-size:32px;font-weight:bold;text-decoration:none}
a.on{background:#facc15;color:#1f2937}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
bool ledOn = false;
bool wifiUp = false;
bool hintDone = false;

// LED'i yakar ya da söndürür ve durumu Seri Port'a yazar.
void setLed(bool on) {
  ledOn = on;
  digitalWrite(PIN_LED, on ? HIGH : LOW);
  Serial.println(on ? "LED yandi" : "LED sondu");
}

// Sayfayı o anki LED durumuna göre kurar ve tarayıcıya gönderir. Düğme bir bağlantıdır: LED
// sönükken /on adresine, yanarken /off adresine götürür.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p>";
  html += ledOn ? TEXT_LED_ON : TEXT_LED_OFF;
  html += "</p>";
  html += ledOn ? "<a class=\"on\" href=\"/off\">" : "<a href=\"/on\">";
  html += ledOn ? TEXT_TURN_OFF : TEXT_TURN_ON;
  html += "</a></body></html>";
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

void handleNotFound() {
  server.send(404, "text/plain; charset=utf-8", TEXT_NOT_FOUND);
}

// Bağlantıyı izler: bağlanınca IP adresini yazar, kopunca haber verir. ESP8266 kopan ağa
// kendiliğinden yeniden bağlanır.
void checkWifi() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (up && !wifiUp) {
    hintDone = true;
    Serial.println("Wi-Fi baglandi");
    Serial.print("Tarayicida ac: ");
    Serial.print("http://");
    Serial.println(WiFi.localIP());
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
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);             // LED sönük başlasın
  Serial.println();
  Serial.println("Web sayfasindan LED");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Koda Wi-Fi adini ve sifresini yaz");
  }
  Serial.println("Wi-Fi'ye baglaniyor");
  // Kart kendi ağını kurmaz, ev ağına bağlanır
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop hiç beklemez: uzun bir delay sayfayı dondurur ve Wi-Fi'yi koparabilir.
void loop() {
  checkWifi();
  server.handleClient();                  // Bekleyen isteği işler
}
