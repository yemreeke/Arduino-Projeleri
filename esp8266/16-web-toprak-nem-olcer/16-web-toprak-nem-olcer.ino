// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Toprak Nem Ölçer: Saksının Nemini Telefonda Gör, Sulama Zamanını Kaçırma
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve saksıdaki toprağın nemini ölçer. Aynı
// ağa bağlı telefonun tarayıcısında kartın IP adresini aç: sayfa nemi
// yüzde olarak gösterir, toprak kuruyunca sulama zamanı uyarısı verir.
// Kuru ve ıslak değerleri kendi sensörüne göre ayarlarsın.
//
// Pinler:
//   GND         -> toprak nem sensörü GND
//   3V3         -> toprak nem sensörü VCC
//   A0 -> toprak nem sensörü AO (AOUT)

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
const unsigned long READ_MS = 1000;       // ms

// ============ KALİBRASYON ============
// Sensör havadayken ve bir bardak suya batmışken Seri Port'ta gördüğün ham değerleri buraya yaz.
// Kapasitif sensörde kuru değer büyük, ıslak değer küçüktür.
const int DRY_VALUE = 850;
const int WET_VALUE = 400;
const int WATER_BELOW = 30;               // %

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Toprak Nemi";
const char TEXT_WATER[] = "SULAMA ZAMANI";
const char TEXT_MOIST[] = "TOPRAK NEMLİ";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
div{font-size:84px;font-weight:bold;margin:0 0 28px;color:#38bdf8}
p{max-width:300px;margin:0 auto;padding:32px 0;border-radius:24px;font-size:24px;font-weight:bold;
background:#166534}
p.a{display:none;background:#f97316;color:#0f172a}
.dry p.a{display:block}
.dry p.b{display:none}
</style></head>)rawliteral";

// Sayfanın betiği: saniyede bir karttan /value adresini ister ve 42 0 gibi kısa bir metin alır: nem
// yüzdesi, ardından sulama gerekiyorsa 1. Sayıyı yazar ve uyarıyı açar ya da kapatır.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
var p=t.split(' ');
document.getElementById('n').textContent=p[0]+'%';
document.body.className=p[1]=='1'?'dry':'';
})},1000);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
int moisture = 0;
bool needsWater = false;
unsigned long lastRead = 0;
bool wifiUp = false;
bool hintDone = false;

// Toprağı ölçer: ham değeri kuru ile ıslak arasında 0-100 yüzdesine çevirir (aralık dışı değerler
// sınıra çekilir) ve sulama gerekip gerekmediğine karar verir. Ham değer kalibrasyon için Seri
// Port'a da yazılır.
void readSoil() {
  if (millis() - lastRead < READ_MS) {
    return;
  }
  lastRead = millis();
  int raw = analogRead(A0);
  moisture = map(constrain(raw, WET_VALUE, DRY_VALUE), DRY_VALUE, WET_VALUE, 0, 100);
  needsWater = moisture < WATER_BELOW;
  Serial.print("Nem: ");
  Serial.print(moisture);
  Serial.print("% (");
  Serial.print(raw);
  Serial.println(")");
}

// Sayfayı o anki duruma göre kurar ve tarayıcıya gönderir. İki cümle de sayfadadır; hangisinin
// görüneceğini görünüm (CSS) seçer.
void sendPage() {
  String html = PAGE_HEAD;
  html += needsWater ? "<body class=\"dry\"><h1>" : "<body><h1>";
  html += TEXT_TITLE;
  html += "</h1><div id=\"n\">";
  html += moisture;
  html += "%</div><p class=\"a\">";
  html += TEXT_WATER;
  html += "</p><p class=\"b\">";
  html += TEXT_MOIST;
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
  String text = String(moisture);
  text += needsWater ? " 1" : " 0";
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
  Serial.println("Web toprak nem olcer");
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
  readSoil();
  server.handleClient();                  // Bekleyen isteği işler
}
