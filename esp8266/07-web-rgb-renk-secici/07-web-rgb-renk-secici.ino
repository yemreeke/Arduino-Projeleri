// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web'den RGB LED Renk Seçici: NodeMCU ile Telefondan Seçtiğin Renk Anında Yansın
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve renk seçicili bir sayfa sunar. Aynı
// ağa bağlı telefonun tarayıcısında kartın IP adresini aç ve bir renk seç:
// RGB LED o renkte yanar. Her renk kırmızı, yeşil ve mavinin karışımıdır;
// kart üç parlaklığı PWM ile ayarlar.
//
// Pinler:
//   D7 (GPIO13) -> 220 ohm direnç -> RGB LED kırmızı bacak
//   D6 (GPIO12) -> 220 ohm direnç -> RGB LED yeşil bacak
//   D5 (GPIO14) -> 220 ohm direnç -> RGB LED mavi bacak
//   GND         -> RGB LED uzun bacak (ortak katot)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; üç renk için serbest pinleri seçtik: D5, D6, D7.
const uint8_t PIN_RED = D7;               // GPIO13
const uint8_t PIN_GREEN = D6;             // GPIO12
const uint8_t PIN_BLUE = D5;              // GPIO14

// ============ RGB LED TÜRÜ ============
// Ortak katot: uzun bacak GND'ye gider, false kalsın. Ortak anot: uzun bacak 3V'a gider, true yaz;
// kod her değeri tersine çevirir (0 tam parlak, 255 sönük).
const bool COMMON_ANODE = false;
// PWM'in en büyük değeri. Çekirdek 3.x varsayılan olarak 255'e kadar sayar, eski sürümler 1023'e;
// setup aralığı sabitler, böylece kod ikisinde de aynı çalışır.
const int PWM_MAX = 255;

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Renk Seçici";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
input{width:220px;height:220px;padding:0;border:0;border-radius:24px;background:none}
p{font-size:40px;font-weight:bold;margin:24px 0 0;font-family:monospace}
</style></head><body>)rawliteral";

// Sayfanın betiği: her yeni renkte rengin kodunu gösterir ve karttan /set?c=RRGGBB adresini ister.
// Bir istek yoldayken yalnız en yeni rengi aklında tutar ve sırada onu yollar; böylece kart
// isteklere boğulmaz.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
var busy=false,next='';
function send(v){
document.getElementById('p').textContent=v;
if(busy){next=v;return}
busy=true;
fetch('/set?c='+v.substring(1)).then(done,done);
}
function done(){busy=false;if(next){var v=next;next='';send(v)}}
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
long color = 0;                           // 0xRRGGBB
bool wifiUp = false;
bool hintDone = false;

// Bir renk kanalını yazar (0-255). Ortak anotlu LED pin LOW iken yanar; o yüzden değeri tersine
// çevrilir.
void writeChannel(uint8_t pin, int level) {
  analogWrite(pin, COMMON_ANODE ? PWM_MAX - level : level);
}

// Rengi sayfa ve Seri Port için metne çevirir, örneğin #ff8800.
String colorCode() {
  char text[8];
  snprintf(text, sizeof(text), "#%06lx", color);
  return String(text);
}

// Rengi kırmızı, yeşil ve maviye ayırır (her biri 0-255) ve üç pine yazar.
void setColor(long value) {
  color = value & 0xFFFFFF;
  writeChannel(PIN_RED, (color >> 16) & 0xFF);
  writeChannel(PIN_GREEN, (color >> 8) & 0xFF);
  writeChannel(PIN_BLUE, color & 0xFF);
  Serial.print("Renk: ");
  Serial.println(colorCode());
}

// Sayfayı o anki renge göre kurar ve tarayıcıya gönderir: renk seçici ve rengin kodu.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><input type=\"color\" value=\"";
  html += colorCode();
  html += "\" oninput=\"send(this.value)\"><p id=\"p\">";
  html += colorCode();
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

// Renk seçici bu adresi ister: c yeni rengin altı haneli onaltılık kodudur. Cevap yalnız rengin
// kodudur, sayfa yerinde kalır.
void handleSet() {
  if (server.hasArg("c")) {
    setColor(strtol(server.arg("c").c_str(), nullptr, 16));
  }
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain", colorCode());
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
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_BLUE, OUTPUT);
  analogWriteRange(PWM_MAX);
  writeChannel(PIN_RED, 0);               // LED sönük başlasın
  writeChannel(PIN_GREEN, 0);
  writeChannel(PIN_BLUE, 0);
  Serial.println();
  Serial.println("Web RGB renk secici");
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
