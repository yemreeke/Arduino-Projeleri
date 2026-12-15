// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Trafik Lambası: NodeMCU ile Telefondan Kırmızı, Sarı, Yeşil ve Otomatik Döngü
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve bir trafik lambası sayfası sunar.
// Aynı ağa bağlı telefonun tarayıcısında kartın IP adresini açınca üç
// yuvarlak lamba görürsün: birine dokununca o LED yanar ya da söner.
// Alttaki düğme otomatik döngüyü başlatır: kırmızı, yeşil, sarı. Kart
// döngü sürerken de sayfaya cevap verir, çünkü süreyi delay ile değil
// millis ile ölçer.
//
// Pinler:
//   D7 (GPIO13) -> 220 ohm direnç -> kırmızı LED anot (uzun bacak)
//   D6 (GPIO12) -> 220 ohm direnç -> sarı LED anot (uzun bacak)
//   D5 (GPIO14) -> 220 ohm direnç -> yeşil LED anot (uzun bacak)
//   GND         -> üç LED'in katodu (kısa bacak, eksi hattı)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; lambalar için serbest pinleri seçtik: D5, D6, D7.
const uint8_t PIN_RED = D7;               // GPIO13
const uint8_t PIN_YELLOW = D6;            // GPIO12
const uint8_t PIN_GREEN = D5;             // GPIO14

// ============ OTOMATİK DÖNGÜ ============
// Her lambanın otomatik döngüde yanık kaldığı süre (ms). Sıra: kırmızı, yeşil, sarı.
const unsigned long PHASE_MS[] = {3000, 3000, 1500};

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Trafik Lambası";
const char TEXT_AUTO[] = "OTOMATİK";
const char TEXT_STOP[] = "DURDUR";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 20px}
div{width:136px;margin:0 auto 24px;padding:16px 0 2px;border-radius:40px;background:#1e293b}
div a{display:block;width:104px;height:104px;margin:0 auto 14px;border-radius:50%;
background:#334155}
a.red.on{background:#ef4444}
a.yellow.on{background:#facc15}
a.green.on{background:#22c55e}
a.b{display:block;max-width:300px;margin:0 auto;padding:26px 0;border-radius:24px;
background:#334155;color:#f8fafc;font-size:28px;font-weight:bold;text-decoration:none}
a.b.on{background:#38bdf8;color:#0f172a}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
bool redOn = false;
bool yellowOn = false;
bool greenOn = false;
bool autoMode = false;
uint8_t phase = 0;                        // 0 kırmızı, 1 yeşil, 2 sarı
unsigned long phaseStart = 0;
bool wifiUp = false;
bool hintDone = false;

// Üç lambayı birden ayarlar ve durumu Seri Port'a yazar: 1 yanık, 0 sönük.
void setLamps(bool red, bool yellow, bool green) {
  redOn = red;
  yellowOn = yellow;
  greenOn = green;
  digitalWrite(PIN_RED, red ? HIGH : LOW);
  digitalWrite(PIN_YELLOW, yellow ? HIGH : LOW);
  digitalWrite(PIN_GREEN, green ? HIGH : LOW);
  Serial.print("Kirmizi Sari Yesil: ");
  Serial.print(red);
  Serial.print(yellow);
  Serial.println(green);
}

// Otomatik döngüyü kapatır; lambalara dokunmaz.
void stopAuto() {
  if (autoMode) {
    autoMode = false;
    Serial.println("Otomatik dongu durdu");
  }
}

// Sayfaya bir yuvarlak lamba ekler. Rengin adı hem görünümü (CSS sınıfı) hem adresi verir: "red"
// için /red. Lamba yanıyorsa "on" sınıfı eklenir.
void addLamp(String &html, const char *color, bool on) {
  html += "<a class=\"";
  html += color;
  html += on ? " on\" href=\"/" : "\" href=\"/";
  html += color;
  html += "\"></a>";
}

// Sayfayı o anki duruma göre kurar ve tarayıcıya gönderir: üç lamba ve otomatik düğmesi.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><div>";
  addLamp(html, "red", redOn);
  addLamp(html, "yellow", yellowOn);
  addLamp(html, "green", greenOn);
  html += autoMode ? "</div><a class=\"b on\" href=\"/auto\">" : "</div><a class=\"b\" href=\"/auto\">";
  html += autoMode ? TEXT_STOP : TEXT_AUTO;
  html += "</a></body></html>";
  // Tarayıcı sayfanın kopyasını saklamasın; her dokunuş karta ulaşmalı.
  server.sendHeader("Cache-Control", "no-store");
  // Otomatik döngüde tarayıcı sayfayı saniyede bir yeniler; ekrandaki lambalar LED'leri izler.
  if (autoMode) {
    server.sendHeader("Refresh", "1");
  }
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

// Bir lambaya dokunmak otomatik döngüyü durdurur ve yalnız o lambayı tersine çevirir.
void handleRed() {
  stopAuto();
  setLamps(!redOn, yellowOn, greenOn);
  goHome();
}

void handleYellow() {
  stopAuto();
  setLamps(redOn, !yellowOn, greenOn);
  goHome();
}

void handleGreen() {
  stopAuto();
  setLamps(redOn, yellowOn, !greenOn);
  goHome();
}

// Otomatik düğmesi: döngü kapalıysa kırmızıdan başlatır, açıksa durdurur ve lambaları söndürür.
void handleAuto() {
  if (autoMode) {
    stopAuto();
    setLamps(false, false, false);
  } else {
    autoMode = true;
    phase = 0;
    phaseStart = millis();
    Serial.println("Otomatik dongu basladi");
    setLamps(true, false, false);
  }
  goHome();
}

void handleNotFound() {
  server.send(404, "text/plain; charset=utf-8", TEXT_NOT_FOUND);
}

// Otomatik döngünün saati: o anki lambanın süresi dolduysa sıradakine geçer. Beklemez, yalnız geçen
// süreye bakar; bu yüzden loop dönmeye ve sayfa çalışmaya devam eder.
void runAuto() {
  if (!autoMode || millis() - phaseStart < PHASE_MS[phase]) {
    return;
  }
  phase = (phase + 1) % 3;
  phaseStart = millis();
  setLamps(phase == 0, phase == 2, phase == 1);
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
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_YELLOW, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);
  digitalWrite(PIN_RED, LOW);             // Lambalar sönük başlasın
  digitalWrite(PIN_YELLOW, LOW);
  digitalWrite(PIN_GREEN, LOW);
  Serial.println();
  Serial.println("Web trafik lambasi");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Koda Wi-Fi adini ve sifresini yaz");
  }
  Serial.println("Wi-Fi'ye baglaniyor");
  // Kart kendi ağını kurmaz, ev ağına bağlanır
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/red", handleRed);
  server.on("/yellow", handleYellow);
  server.on("/green", handleGreen);
  server.on("/auto", handleAuto);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop hiç beklemez: uzun bir delay sayfayı dondurur ve Wi-Fi'yi koparabilir.
void loop() {
  checkWifi();
  runAuto();
  server.handleClient();                  // Bekleyen isteği işler
}
