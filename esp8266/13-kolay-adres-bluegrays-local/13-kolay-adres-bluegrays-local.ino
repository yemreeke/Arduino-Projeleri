// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Kolay Adres: IP Ezberleme, Tarayıcıya bluegrays.local Yaz, LED'i Telefondan Yak
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve kendine ağda bir ad verir. IP
// adresini ezberlemeden, aynı ağa bağlı telefonun tarayıcısına
// bluegrays.local yaz: LED'i açıp kapatan sayfa açılır. Bu adı telefonlara
// mDNS denen bir servis duyurur; IP adresi de Seri Port'a yazılır.
//
// Pinler:
//   D5 (GPIO14) -> 220 ohm direnç -> LED anot (uzun bacak)
//   GND         -> LED katot (kısa bacak, eksi hattı)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ KOLAY ADRES ============
// Kartın ağdaki adı: tarayıcıya http://bluegrays.local yazınca bu kart açılır. Aynı ağda iki kart
// varsa adları farklı olmalı.
const char *const HOST_NAME = "bluegrays";

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; LED için serbest pin D5'i seçtik.
const uint8_t PIN_LED = D5;               // GPIO14

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Kolay Adres";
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
a.on{background:#facc15;color:#0f172a}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
bool ledOn = false;
bool mdnsUp = false;
bool wifiUp = false;
bool hintDone = false;

// LED'i yakar ya da söndürür.
void setLed(bool on) {
  ledOn = on;
  digitalWrite(PIN_LED, on ? HIGH : LOW);
}

// Kolay adresi duyurur. mDNS yalnız Wi-Fi bağlıyken başlatılabilir; o yüzden setup'ta değil,
// bağlanınca çağrılır.
void startMdns() {
  if (!mdnsUp && MDNS.begin(HOST_NAME)) {
    mdnsUp = true;
    MDNS.addService("http", "tcp", 80);
  }
  if (mdnsUp) {
    Serial.print("Kolay adres: ");
    Serial.print("http://");
    Serial.print(HOST_NAME);
    Serial.println(".local");
  }
}

// Sayfayı kurar ve tarayıcıya gönderir: tek büyük düğme, üzerinde o anki durum.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += ledOn ? "</h1><a class=\"on\" href=\"/toggle\">" : "</h1><a href=\"/toggle\">";
  html += ledOn ? TEXT_ON : TEXT_OFF;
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
  setLed(!ledOn);
  Serial.println(ledOn ? "LED yandi" : "LED sondu");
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
    startMdns();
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
  setLed(false);
  Serial.println();
  Serial.println("Kolay adres: bluegrays.local");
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
  MDNS.update();                          // Ad sorularına cevap verir
  server.handleClient();                  // Bekleyen isteği işler
}
