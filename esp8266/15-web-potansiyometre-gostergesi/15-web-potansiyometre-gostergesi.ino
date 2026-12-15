// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Potansiyometre Göstergesi: Mili Çevir, Telefondaki İbre Canlı Dönsün
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve potansiyometrenin konumunu web
// sayfasında bir ibreyle gösterir. Aynı ağa bağlı telefonun tarayıcısında
// kartın IP adresini aç ve potansiyometreyi çevir: ibre canlı olarak
// döner. Sayfa değeri karttan saniyede beş kez sorar.
//
// Pinler:
//   3V3         -> potansiyometrenin bir kenar bacağı
//   A0 -> potansiyometrenin orta bacağı
//   GND         -> potansiyometrenin diğer kenar bacağı

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ ÖLÇÜM ============
// A0 kartın tek analog girişidir; NodeMCU 0 ile 3.3 V arasını 0 ile 1023 olarak okur. A0'ı her
// turda okumak Wi-Fi'yi aksatır, bu yüzden ölçümler aralıklı yapılır.
const unsigned long READ_MS = 50;         // ms

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Potansiyometre";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
div{position:relative;width:280px;height:140px;margin:0 auto;border-radius:140px 140px 0 0;
background:#334155;overflow:hidden}
i{position:absolute;left:136px;bottom:0;width:8px;height:124px;border-radius:4px;background:#f472b6;
transform-origin:50% 100%}
p{font-size:72px;font-weight:bold;margin:20px 0 0;color:#f472b6}
</style></head><body>)rawliteral";

// Sayfanın betiği: saniyede beş kez karttan /value adresini ister, gelen yüzdeyi yazar ve ibreyi o
// açıya çevirir (0 solda, 100 sağda).
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
document.getElementById('n').textContent=t+'%';
document.getElementById('i').style.transform='rotate('+(t*1.8-90)+'deg)';
})},200);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
float smooth = 0;
int potPercent = 0;
unsigned long lastRead = 0;
bool wifiUp = false;
bool hintDone = false;

// Potansiyometreyi okur. Wi-Fi açıkken A0 biraz titrer, bu yüzden okumalar yumuşatılır: yeni okuma
// yüzde 25, eski ortalama yüzde 75 ağırlık alır.
void readPot() {
  if (millis() - lastRead < READ_MS) {
    return;
  }
  lastRead = millis();
  smooth = smooth * 0.75f + analogRead(A0) * 0.25f;
  int percent = lround(smooth * 100 / 1023);
  if (percent != potPercent) {
    potPercent = percent;
    Serial.print("Potansiyometre: ");
    Serial.print(potPercent);
    Serial.println("%");
  }
}

// Sayfayı o anki değerle kurar ve tarayıcıya gönderir; sonrasını betik günceller.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><div><i id=\"i\" style=\"transform:rotate(";
  html += potPercent * 180 / 100 - 90;
  html += "deg)\"></i></div><p id=\"n\">";
  html += potPercent;
  html += "%</p>";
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
  String text = String(potPercent);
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
  Serial.println();
  Serial.println("Web potansiyometre gostergesi");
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
  readPot();
  server.handleClient();                  // Bekleyen isteği işler
}
