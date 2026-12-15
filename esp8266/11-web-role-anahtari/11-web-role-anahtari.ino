// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Röle Anahtarı: Telefondan Dokun, NodeMCU Röleyi Açıp Kapatsın
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve tek düğmeli bir sayfa sunar. Aynı ağa
// bağlı telefonun tarayıcısında kartın IP adresini aç ve düğmeye dokun:
// röle çeker, bir daha dokununca bırakır. Röle bir anahtardır; COM ve NO
// uçlarına bağladığın fanı ya da lambayı açıp kapatır.
//
// Pinler:
//   D5 (GPIO14) -> röle modülü IN (S)
//   GND         -> röle modülü GND (-)
//   VIN (5 V)   -> röle modülü VCC (+)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; oraya bağlı bir röle açılışta çekip bırakabilir.
// Röle için serbest pin D5'i seçtik.
const uint8_t PIN_RELAY = D5;             // GPIO14
// Çoğu röle modülü ters çalışır: IN bacağı LOW olunca röle çeker. Seninki HIGH ile çekiyorsa false
// yap.
const bool RELAY_ACTIVE_LOW = true;

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Röle Anahtarı";
const char TEXT_ON[] = "AÇIK";
const char TEXT_OFF[] = "KAPALI";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
a{display:block;width:240px;height:240px;margin:0 auto;border-radius:50%;background:#334155;
color:#f8fafc;font-size:36px;font-weight:bold;line-height:240px;text-decoration:none}
a.on{background:#22c55e;color:#0f172a}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
bool relayOn = false;
bool wifiUp = false;
bool hintDone = false;

// Röleyi açar ya da kapatır. Pine yazılan seviye modülün türüne göre seçilir.
void setRelay(bool on) {
  relayOn = on;
  digitalWrite(PIN_RELAY, on == RELAY_ACTIVE_LOW ? LOW : HIGH);
}

// Sayfayı kurar ve tarayıcıya gönderir: tek büyük düğme, üzerinde o anki durum.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += relayOn ? "</h1><a class=\"on\" href=\"/toggle\">" : "</h1><a href=\"/toggle\">";
  html += relayOn ? TEXT_ON : TEXT_OFF;
  html += "</a></body></html>";
  // Tarayıcı sayfanın kopyasını saklamasın; her dokunuş karta ulaşmalı.
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// İşini bitiren adres tarayıcıyı ana sayfaya yollar (303). Böylece adres çubuğunda hep / kalır ve
// sayfayı yenilemek son dokunuşu tekrarlamaz.
void goHome() {
  server.sendHeader("Location", "/");
  server.send(303);
}

// Her adresin kendi fonksiyonu var; tarayıcı o adresi isteyince çalışır.
void handleRoot() {
  sendPage();
}

// Düğmenin adresi: durumu tersine çevirir (açıksa kapatır, kapalıysa açar).
void handleToggle() {
  setRelay(!relayOn);
  Serial.println(relayOn ? "Role cekti" : "Role birakti");
  goHome();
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
  // Önce seviye yazılır, sonra pin çıkış yapılır; böylece röle açılışta bir an bile çekmez.
  setRelay(false);
  pinMode(PIN_RELAY, OUTPUT);
  Serial.println();
  Serial.println("Web role anahtari");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Koda Wi-Fi adini ve sifresini yaz");
  }
  Serial.println("Wi-Fi'ye baglaniyor");
  // Kart kendi ağını kurmaz, ev ağına bağlanır
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop hiç beklemez: uzun bir delay sayfayı dondurur ve Wi-Fi'yi koparabilir.
void loop() {
  checkWifi();
  server.handleClient();                  // Bekleyen isteği işler
}
