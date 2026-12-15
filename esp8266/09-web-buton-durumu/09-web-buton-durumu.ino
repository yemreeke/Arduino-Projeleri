// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web'den Buton Durumu: NodeMCU'daki Butona Bas, Telefondaki Sayfa Anında Göstersin
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve bir butonun durumunu web sayfasında
// gösterir. Aynı ağa bağlı telefonun tarayıcısında kartın IP adresini aç:
// breadboard'daki butona basınca sayfa basıldı yazar ve basışı sayar.
// Sayfa durumu karttan saniyede üç kez sorar; o yüzden butonu
// kendiliğinden izler.
//
// Pinler:
//   D5 (GPIO14) -> butonun bir bacağı
//   GND         -> butonun diğer bacağı (diğer sütun)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; oraya bağlı bir buton kartın açılmasını
// engelleyebilir. Buton için serbest pin D5'i seçtik.
const uint8_t PIN_BUTTON = D5;            // GPIO14
const unsigned long DEBOUNCE_MS = 30;     // ms

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Buton Durumu";
const char TEXT_PRESSED[] = "BASILDI";
const char TEXT_RELEASED[] = "BIRAKILDI";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
p{max-width:300px;margin:0 auto;padding:44px 0;border-radius:24px;font-size:30px;font-weight:bold;
background:#334155}
p.a{display:none;background:#22c55e;color:#0f172a}
.on p.a{display:block}
.on p.b{display:none}
div{font-size:72px;font-weight:bold;margin:28px 0 0;color:#38bdf8}
</style></head>)rawliteral";

// Sayfanın betiği: saniyede üç kez karttan /state adresini ister ve 1 7 gibi kısa bir metin alır:
// basılı mı, ardından basış sayısı. Buna göre sayfanın görünümünü değiştirir ve sayıyı yazar.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/state').then(function(r){return r.text()}).then(function(t){
document.body.className=t.charAt(0)=='1'?'on':'';
document.getElementById('n').textContent=t.substring(2);
})},300);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
bool pressed = false;
bool lastReading = false;
unsigned long lastChange = 0;
unsigned int pressCount = 0;
bool wifiUp = false;
bool hintDone = false;

// Butonu beklemeden okur. INPUT_PULLUP pini HIGH tutar; basınca pin GND'ye bağlanır, yani LOW
// basılı demektir. Değişiklik, pin DEBOUNCE_MS boyunca aynı kalınca sayılır.
void readButton() {
  bool reading = digitalRead(PIN_BUTTON) == LOW;
  if (reading != lastReading) {
    lastReading = reading;
    lastChange = millis();
  }
  if (reading == pressed || millis() - lastChange < DEBOUNCE_MS) {
    return;
  }
  pressed = reading;
  if (pressed) {
    pressCount++;
    Serial.print("Buton basildi: ");
    Serial.println(pressCount);
  } else {
    Serial.println("Buton birakildi");
  }
}

// Sayfayı o anki duruma göre kurar ve tarayıcıya gönderir. İki sözcük de sayfadadır; hangisinin
// görüneceğini görünüm (CSS) seçer.
void sendPage() {
  String html = PAGE_HEAD;
  html += pressed ? "<body class=\"on\"><h1>" : "<body><h1>";
  html += TEXT_TITLE;
  html += "</h1><p class=\"a\">";
  html += TEXT_PRESSED;
  html += "</p><p class=\"b\">";
  html += TEXT_RELEASED;
  html += "</p><div id=\"n\">";
  html += pressCount;
  html += "</div>";
  html += PAGE_SCRIPT;
  // Tarayıcı sayfanın kopyasını saklamasın; her dokunuş karta ulaşmalı.
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// Her adresin kendi fonksiyonu var; tarayıcı o adresi isteyince çalışır.
void handleRoot() {
  sendPage();
}

// Betik bu adresi ister. Cevap kısa bir metindir: 1 ya da 0, bir boşluk ve basış sayısı.
void handleState() {
  String text = pressed ? "1 " : "0 ";
  text += pressCount;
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
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  Serial.println();
  Serial.println("Web buton durumu");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Koda Wi-Fi adini ve sifresini yaz");
  }
  Serial.println("Wi-Fi'ye baglaniyor");
  // Kart kendi ağını kurmaz, ev ağına bağlanır
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/state", handleState);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop hiç beklemez: uzun bir delay sayfayı dondurur ve Wi-Fi'yi koparabilir.
void loop() {
  checkWifi();
  readButton();
  server.handleClient();                  // Bekleyen isteği işler
}
