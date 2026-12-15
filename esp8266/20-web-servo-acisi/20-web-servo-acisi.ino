// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web'den Servo Açısı: Telefondaki Kaydırıcıyla SG90 Servoyu Döndür
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve tek kaydırıcılı bir sayfa sunar. Aynı
// ağa bağlı telefonun tarayıcısında kartın IP adresini aç ve kaydırıcıyı
// oynat: SG90 servo 0 ile 180 derece arasında parmağını izler. Servo
// gücünü 3V3'ten değil VIN'den (5 V) alır.
//
// Pinler:
//   D2 (GPIO4)  -> servo sinyal (turuncu)
//   VIN (5 V)   -> servo artı (kırmızı)
//   GND         -> servo eksi (kahverengi)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; servo için serbest pin D2'yi seçtik.
const uint8_t PIN_SERVO = D2;             // GPIO4

// ============ SERVO ============
// SG90'ın tam 0-180 derece dönmesini sağlayan darbe genişliği sınırları (mikrosaniye). Servo
// uçlarda zorlanıp vızıldıyorsa aralığı daralt.
const int PULSE_MIN_US = 500;
const int PULSE_MAX_US = 2400;

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Servo Açısı";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
p{font-size:72px;font-weight:bold;margin:0 0 28px;color:#34d399}
input{width:100%;max-width:320px;height:56px;accent-color:#34d399}
</style></head><body>)rawliteral";

// Sayfanın betiği: kaydırıcı her oynadığında açıyı gösterir ve karttan /set?a=AÇI adresini ister.
// Bir istek yoldayken yalnız en yeni değeri aklında tutar ve sırada onu yollar; böylece kart
// isteklere boğulmaz.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
var busy=false,next=-1;
function send(v){
document.getElementById('p').textContent=v+'\u00b0';
if(busy){next=v;return}
busy=true;
fetch('/set?a='+v).then(done,done);
}
function done(){busy=false;if(next>=0){var v=next;next=-1;send(v)}}
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
Servo servo;
int angle = 90;
bool wifiUp = false;
bool hintDone = false;

// Açıyı 0-180 arasına sınırlar ve servoyu oraya döndürür.
void setAngle(int value) {
  angle = constrain(value, 0, 180);
  servo.write(angle);
  Serial.print("Aci: ");
  Serial.println(angle);
}

// Sayfayı o anki açıya göre kurar ve tarayıcıya gönderir: sayı ve kaydırıcı.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p id=\"p\">";
  html += angle;
  html += "&deg;</p><input type=\"range\" min=\"0\" max=\"180\" value=\"";
  html += angle;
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

// Kaydırıcı bu adresi ister: a yeni açıdır. Cevap yalnız sayıdır, sayfa yerinde kalır.
void handleSet() {
  if (server.hasArg("a")) {
    setAngle(server.arg("a").toInt());
  }
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain", String(angle));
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
  servo.attach(PIN_SERVO, PULSE_MIN_US, PULSE_MAX_US);
  servo.write(angle);                     // Ortadan başla
  Serial.println();
  Serial.println("Web servo acisi");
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
