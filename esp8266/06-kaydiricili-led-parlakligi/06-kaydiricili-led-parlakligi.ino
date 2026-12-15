// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Kaydırıcıyla LED Parlaklığı: NodeMCU ile Telefondan PWM Ayarı
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve tek kaydırıcılı bir sayfa sunar. Aynı
// ağa bağlı telefonun tarayıcısında kartın IP adresini aç ve kaydırıcıyı
// oynat: LED parmağını izler. Kart parlaklığı PWM ile ayarlar: pini çok
// hızlı açıp kapatır, açık kalma payı büyüdükçe LED daha parlak görünür.
//
// Pinler:
//   D5 (GPIO14) -> 220 ohm direnç -> LED anot (uzun bacak)
//   GND         -> LED katot (kısa bacak, eksi hattı)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; LED için serbest pin D5'i seçtik.
const uint8_t PIN_LED = D5;               // GPIO14

// ============ PARLAKLIK ============
// PWM'in en büyük değeri. Çekirdek 3.x varsayılan olarak 255'e kadar sayar, eski sürümler 1023'e;
// setup aralığı sabitler, böylece kod ikisinde de aynı çalışır.
const int PWM_MAX = 255;

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "LED Parlaklığı";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
p{font-size:72px;font-weight:bold;margin:0 0 28px;color:#facc15}
input{width:100%;max-width:320px;height:56px;accent-color:#facc15}
</style></head><body>)rawliteral";

// Sayfanın betiği: kaydırıcı her oynadığında sayıyı gösterir ve karttan /set?v=SAYI adresini ister.
// Bir istek yoldayken yalnız en yeni değeri aklında tutar ve sırada onu yollar; böylece kart
// isteklere boğulmaz.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
var busy=false,next=-1;
function send(v){
document.getElementById('p').textContent=v+'%';
if(busy){next=v;return}
busy=true;
fetch('/set?v='+v).then(done,done);
}
function done(){busy=false;if(next>=0){var v=next;next=-1;send(v)}}
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
int percent = 0;
bool wifiUp = false;
bool hintDone = false;

// Yüzdeyi (0-100) PWM değerine çevirir ve LED pinine yazar.
void setBrightness(int value) {
  percent = constrain(value, 0, 100);
  analogWrite(PIN_LED, map(percent, 0, 100, 0, PWM_MAX));
  Serial.print("Parlaklik: ");
  Serial.print(percent);
  Serial.println("%");
}

// Sayfayı o anki parlaklığa göre kurar ve tarayıcıya gönderir: sayı ve kaydırıcı.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p id=\"p\">";
  html += percent;
  html += "%</p><input type=\"range\" min=\"0\" max=\"100\" value=\"";
  html += percent;
  html += "\" oninput=\"send(this.value)\">";
  html += PAGE_SCRIPT;
  // Tarayıcı sayfanın kopyasını saklamasın; her dokunuş karta ulaşmalı.
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// Her adresin kendi fonksiyonu var; tarayıcı o adresi isteyince çalışır.
void handleRoot() {
  sendPage();
}

// Kaydırıcı bu adresi ister: v yeni yüzdedir. Cevap yalnız sayıdır, sayfa yerinde kalır.
void handleSet() {
  if (server.hasArg("v")) {
    setBrightness(server.arg("v").toInt());
  }
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain", String(percent));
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
  analogWriteRange(PWM_MAX);
  digitalWrite(PIN_LED, LOW);             // LED sönük başlasın
  Serial.println();
  Serial.println("Kaydiricili LED");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Koda Wi-Fi adini ve sifresini yaz");
  }
  Serial.println("Wi-Fi'ye baglaniyor");
  // Kart kendi ağını kurmaz, ev ağına bağlanır
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop hiç beklemez: uzun bir delay sayfayı dondurur ve Wi-Fi'yi koparabilir.
void loop() {
  checkWifi();
  server.handleClient();                  // Bekleyen isteği işler
}
