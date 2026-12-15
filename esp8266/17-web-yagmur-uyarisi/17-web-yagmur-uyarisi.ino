// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Yağmur Uyarısı: Yağmur Başlayınca Telefondaki Sayfa Haber Versin
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve yağmur sensörünü iki saniyede bir
// denetler. Aynı ağa bağlı telefonun tarayıcısında kartın IP adresini aç:
// sensöre su damlayınca sayfa yağmur var der. Sensöre yalnız ölçüm anında
// güç verilir; böylece plakası paslanmaz.
//
// Pinler:
//   D5 (GPIO14) -> yağmur sensörü modülü VCC
//   GND         -> yağmur sensörü modülü GND
//   D2 (GPIO4)  -> yağmur sensörü modülü DO

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; sensör için serbest pinler D5 ve D2'yi seçtik.
// Modül birkaç miliamper çeker, bir pin bunu sağlayabilir.
const uint8_t PIN_POWER = D5;             // GPIO14
const uint8_t PIN_RAIN = D2;              // GPIO4
const unsigned long MEASURE_MS = 2000;    // ms
const unsigned long SETTLE_MS = 100;      // ms

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Yağmur Uyarısı";
const char TEXT_RAIN[] = "YAĞMUR VAR";
const char TEXT_DRY[] = "YAĞMUR YOK";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
p{max-width:300px;margin:0 auto;padding:64px 0;border-radius:24px;font-size:28px;font-weight:bold;
background:#334155}
p.a{display:none;background:#38bdf8;color:#0f172a}
.on p.a{display:block}
.on p.b{display:none}
</style></head>)rawliteral";

// Sayfanın betiği: saniyede bir karttan /value adresini ister; cevap yağmur varsa 1, yoksa 0'dır.
// Buna göre sayfanın görünümünü değiştirir.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
document.body.className=t=='1'?'on':'';
})},1000);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
bool raining = false;
bool powered = false;
unsigned long lastMeasure = 0;
bool wifiUp = false;
bool hintDone = false;

// Sensöre yalnız ölçerken güç verir: sürekli akım taşıyan sensör plakası paslanır. Gücü açar,
// SETTLE_MS sonra DO bacağını okur ve gücü keser. Modül plaka ıslakken DO bacağını LOW yapar.
void measureRain() {
  if (!powered) {
    if (millis() - lastMeasure < MEASURE_MS) {
      return;
    }
    lastMeasure = millis();
    digitalWrite(PIN_POWER, HIGH);
    powered = true;
    return;
  }
  if (millis() - lastMeasure < SETTLE_MS) {
    return;
  }
  bool wet = digitalRead(PIN_RAIN) == LOW;
  digitalWrite(PIN_POWER, LOW);
  powered = false;
  if (wet != raining) {
    raining = wet;
    Serial.println(raining ? "Yagmur basladi" : "Yagmur durdu");
  }
}

// Sayfayı o anki duruma göre kurar ve tarayıcıya gönderir. İki cümle de sayfadadır; hangisinin
// görüneceğini görünüm (CSS) seçer.
void sendPage() {
  String html = PAGE_HEAD;
  html += raining ? "<body class=\"on\"><h1>" : "<body><h1>";
  html += TEXT_TITLE;
  html += "</h1><p class=\"a\">";
  html += TEXT_RAIN;
  html += "</p><p class=\"b\">";
  html += TEXT_DRY;
  html += "</p>";
  html += PAGE_SCRIPT;
  // Tarayıcı sayfanın kopyasını saklamasın; her dokunuş karta ulaşmalı.
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// Her adresin kendi fonksiyonu var; tarayıcı o adresi isteyince çalışır.
void handleRoot() {
  sendPage();
}

// Betik bu adresi ister. Cevap kısa bir metindir, sayfa yerinde kalır.
void handleValue() {
  String text = raining ? "1" : "0";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain", text);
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
  pinMode(PIN_POWER, OUTPUT);
  digitalWrite(PIN_POWER, LOW);
  pinMode(PIN_RAIN, INPUT);
  Serial.println();
  Serial.println("Web yagmur uyarisi");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Koda Wi-Fi adini ve sifresini yaz");
  }
  Serial.println("Wi-Fi'ye baglaniyor");
  // Kart kendi ağını kurmaz, ev ağına bağlanır
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/value", handleValue);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop hiç beklemez: uzun bir delay sayfayı dondurur ve Wi-Fi'yi koparabilir.
void loop() {
  checkWifi();
  measureRain();
  server.handleClient();                  // Bekleyen isteği işler
}
