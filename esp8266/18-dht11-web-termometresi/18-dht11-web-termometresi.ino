// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 DHT11 Web Termometresi: Odanın Sıcaklığını ve Nemini Telefonda Gör
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır, odanın sıcaklığını ve nemini DHT11 ile
// ölçer. Aynı ağa bağlı her telefonun tarayıcısında kartın IP adresini aç:
// sayfa sıcaklığı ve nemi gösterir, iki saniyede bir kendini günceller.
// Sensör okunamazsa sayfada sayı yerine çizgi görürsün.
//
// Pinler:
//   GND         -> DHT11 GND (-)
//   3V3         -> DHT11 VCC (+)
//   D2 (GPIO4)  -> DHT11 DATA (S, OUT)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DHT.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; sensör için serbest pin D2'yi seçtik.
const uint8_t PIN_DHT = D2;               // GPIO4
const unsigned long READ_MS = 2000;       // ms

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Oda Termometresi";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
p{font-size:84px;font-weight:bold;margin:0 0 20px;color:#fb923c}
p.h{color:#38bdf8}
</style></head><body>)rawliteral";

// Sayfanın betiği: iki saniyede bir karttan /value adresini ister ve 23 45 gibi kısa bir metin
// alır: sıcaklık ve nem. Sensör okunamıyorsa cevap bir çizgidir.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
var p=t.split(' ');
document.getElementById('t').textContent=p[0];
document.getElementById('h').textContent=p[1]||'-';
})},2000);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
DHT dht(PIN_DHT, DHT11);
int temperature = 0;
int humidity = 0;
bool sensorOk = false;
bool failShown = false;
unsigned long lastRead = 0;
bool wifiUp = false;
bool hintDone = false;

// Sensörü iki saniyede bir okur; DHT11 daha sık sorulursa hata verir. Okuma başarısızsa (NAN) eski
// değerler gösterilmez, sayfa çizgi yazar.
void readSensor() {
  if (millis() - lastRead < READ_MS) {
    return;
  }
  lastRead = millis();
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) {
    sensorOk = false;
    if (!failShown) {
      failShown = true;
      Serial.println("Sensor okunamadi");
    }
    return;
  }
  sensorOk = true;
  failShown = false;
  temperature = lround(t);
  humidity = lround(h);
  Serial.print("Sicaklik: ");
  Serial.print(temperature);
  Serial.print(" C  ");
  Serial.print("Nem: ");
  Serial.print(humidity);
  Serial.println("%");
}

// Sıcaklık ve nemi tek metinde birleştirir: 23 45. Sensör okunamıyorsa bir çizgi.
String valueText() {
  if (!sensorOk) {
    return "-";
  }
  String text = String(temperature);
  text += " ";
  text += humidity;
  return text;
}

// Sayfayı o anki değerlerle kurar ve tarayıcıya gönderir; sonrasını betik günceller.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p><span id=\"t\">";
  html += sensorOk ? String(temperature) : String("-");
  html += "</span> &deg;C</p><p class=\"h\"><span id=\"h\">";
  html += sensorOk ? String(humidity) : String("-");
  html += "</span> %</p>";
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
  dht.begin();
  Serial.println();
  Serial.println("DHT11 web termometresi");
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
  readSensor();
  server.handleClient();                  // Bekleyen isteği işler
}
