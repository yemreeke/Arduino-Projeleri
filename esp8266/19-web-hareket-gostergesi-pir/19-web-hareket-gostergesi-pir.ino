// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Hareket Göstergesi: PIR Sensörü Hareket Görünce Telefondaki Sayfa Kırmızıya Dönsün
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve PIR sensörünü izler. Aynı ağa bağlı
// telefonun tarayıcısında kartın IP adresini aç: sensör hareket görünce
// sayfa kırmızıya döner, kaçıncı hareket olduğunu ve saatini yazar. Sensör
// açıldıktan sonra 30 saniye ısınır; bu sürede gelen sinyaller sayılmaz.
//
// Pinler:
//   GND         -> PIR sensörü GND
//   D2 (GPIO4)  -> PIR sensörü OUT
//   VIN (5 V)   -> PIR sensörü VCC

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; sensör için serbest pin D2'yi seçtik.
const uint8_t PIN_PIR = D2;               // GPIO4
// HC-SR501 açıldıktan sonra odayı öğrenmek için bir süre ister ve bu sırada yanlış sinyal
// verebilir.
const unsigned long WARMUP_MS = 30000;    // ms

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Hareket Göstergesi";
const char TEXT_MOTION[] = "HAREKET VAR";
const char TEXT_QUIET[] = "HAREKET YOK";
const char TEXT_WARMUP[] = "SENSÖR ISINIYOR";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
p{display:none;max-width:300px;margin:0 auto;padding:44px 0;border-radius:24px;font-size:26px;
font-weight:bold;background:#334155}
p.a{background:#ef4444}
p.c{background:#a16207}
.on p.a,.off p.b,.wait p.c{display:block}
div{font-size:72px;font-weight:bold;margin:24px 0 0;color:#38bdf8}
span{display:block;font-size:26px;margin:8px 0 0;color:#94a3b8}
</style></head>)rawliteral";

// Sayfanın betiği: saniyede iki kez karttan /value adresini ister ve 1 3 12 gibi kısa bir metin
// alır: durum (0 hareket yok, 1 hareket var, 2 ısınıyor), hareket sayısı ve son hareketten beri
// geçen saniye. Son hareketin saatini telefonun kendi saatinden hesaplar.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
var p=t.split(' ');
document.body.className=['off','on','wait'][p[0]];
document.getElementById('n').textContent=p[1];
if(p[1]>0)document.getElementById('s').textContent=new Date(Date.now()-p[2]*1000).toLocaleTimeString();
})},500);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
bool ready = false;
bool motion = false;
unsigned int motionCount = 0;
unsigned long lastMotion = 0;
bool wifiUp = false;
bool hintDone = false;

// Sensörü okur. HC-SR501 hareket görünce OUT bacağını HIGH yapar ve birkaç saniye öyle tutar.
// Isınma süresi bitmeden gelen sinyaller sayılmaz.
void readMotion() {
  if (!ready) {
    if (millis() < WARMUP_MS) {
      return;
    }
    ready = true;
    Serial.println("Sensor hazir");
  }
  bool now = digitalRead(PIN_PIR) == HIGH;
  if (now == motion) {
    return;
  }
  motion = now;
  if (motion) {
    motionCount++;
    lastMotion = millis();
    Serial.print("Hareket: ");
    Serial.println(motionCount);
  } else {
    Serial.println("Hareket bitti");
  }
}

// Durumu tek metinde toplar: durum, hareket sayısı ve son hareketten beri geçen saniye.
String valueText() {
  String text = !ready ? "2 " : motion ? "1 " : "0 ";
  text += motionCount;
  text += " ";
  text += (millis() - lastMotion) / 1000;
  return text;
}

// Sayfayı o anki duruma göre kurar ve tarayıcıya gönderir. Üç cümle de sayfadadır; hangisinin
// görüneceğini görünüm (CSS) seçer.
void sendPage() {
  String html = PAGE_HEAD;
  html += !ready ? "<body class=\"wait\">" : motion ? "<body class=\"on\">" : "<body class=\"off\">";
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p class=\"a\">";
  html += TEXT_MOTION;
  html += "</p><p class=\"b\">";
  html += TEXT_QUIET;
  html += "</p><p class=\"c\">";
  html += TEXT_WARMUP;
  html += "</p><div id=\"n\">";
  html += motionCount;
  html += "</div><span id=\"s\"></span>";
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
  String text = valueText();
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
  pinMode(PIN_PIR, INPUT);
  Serial.println();
  Serial.println("Web hareket gostergesi");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Koda Wi-Fi adini ve sifresini yaz");
  }
  Serial.println("Wi-Fi'ye baglaniyor");
  // Kart kendi ağını kurmaz, ev ağına bağlanır
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Sensor isiniyor");

  server.on("/", handleRoot);
  server.on("/value", handleValue);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop hiç beklemez: uzun bir delay sayfayı dondurur ve Wi-Fi'yi koparabilir.
void loop() {
  checkWifi();
  readMotion();
  server.handleClient();                  // Bekleyen isteği işler
}
