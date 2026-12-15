// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Kapı Zili: Telefondaki Zile Dokun, NodeMCU Ding Dong Çalsın
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve bir kapı zili sayfası sunar. Aynı ağa
// bağlı telefonun tarayıcısında kartın IP adresini aç ve zile dokun:
// buzzer iki kez ding dong çalar. Melodinin süresi delay ile değil millis
// ile ölçülür; kart çalarken de sayfaya cevap verir.
//
// Pinler:
//   D5 (GPIO14) -> pasif buzzer artı (+) bacak
//   GND         -> pasif buzzer diğer bacak

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// D3, D4 ve D8 kart açılırken özel görev yapar; buzzer için serbest pin D5'i seçtik.
const uint8_t PIN_BUZZER = D5;            // GPIO14

// ============ MELODİ ============
// Her notanın frekansı (Hz) ve süresi (ms). 0 Hz sus demektir. tone pasif buzzer ister; aktif
// buzzer yalnız tek bir ses verir.
const unsigned int NOTE_HZ[] = {659, 523, 0, 659, 523};
const unsigned long NOTE_MS[] = {300, 500, 200, 300, 500};
const uint8_t NOTE_COUNT = 5;

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Kapı Zili";
const char TEXT_RING[] = "ZİLİ ÇAL";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
a{display:block;width:240px;height:240px;margin:0 auto;border-radius:50%;background:#334155;
color:#f8fafc;font-size:28px;font-weight:bold;line-height:240px;text-decoration:none}
a.on{background:#facc15;color:#0f172a}
p{font-size:56px;font-weight:bold;margin:24px 0 0;color:#38bdf8}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
bool ringing = false;
uint8_t noteIndex = 0;
unsigned long noteStart = 0;
unsigned int ringCount = 0;
bool wifiUp = false;
bool hintDone = false;

// Sıradaki notayı başlatır: tone, başka bir şey söylenene kadar pini o frekansta açıp kapatır. Sus
// notasında ses kesilir.
void startNote() {
  if (NOTE_HZ[noteIndex] > 0) {
    tone(PIN_BUZZER, NOTE_HZ[noteIndex]);
  } else {
    noTone(PIN_BUZZER);
  }
  noteStart = millis();
}

// Sayfayı kurar ve tarayıcıya gönderir: zil düğmesi ve zilin kaç kez çaldığı.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += ringing ? "</h1><a class=\"on\" href=\"/ring\">" : "</h1><a href=\"/ring\">";
  html += TEXT_RING;
  html += "</a><p>";
  html += ringCount;
  html += "</p></body></html>";
  // Tarayıcı sayfanın kopyasını saklamasın; her dokunuş karta ulaşmalı.
  server.sendHeader("Cache-Control", "no-store");
  // Zil çalarken tarayıcı sayfayı iki saniye sonra yeniler; düğme eski haline döner.
  if (ringing) {
    server.sendHeader("Refresh", "2");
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

// Zil düğmesi: melodiyi ilk notadan başlatır. Melodi çalarken gelen dokunuş bir şey değiştirmez.
void handleRing() {
  if (!ringing) {
    ringing = true;
    noteIndex = 0;
    ringCount++;
    startNote();
    Serial.print("Zil caldi: ");
    Serial.println(ringCount);
  }
  goHome();
}

void handleNotFound() {
  server.send(404, "text/plain; charset=utf-8", TEXT_NOT_FOUND);
}

// Melodinin saati: çalan notanın süresi dolduysa sıradakine geçer, son notadan sonra susar.
// Beklemez, yalnız geçen süreye bakar; bu yüzden loop dönmeye ve sayfa çalışmaya devam eder.
void runMelody() {
  if (!ringing || millis() - noteStart < NOTE_MS[noteIndex]) {
    return;
  }
  noteIndex++;
  if (noteIndex >= NOTE_COUNT) {
    ringing = false;
    noTone(PIN_BUZZER);
    return;
  }
  startNote();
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
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
  Serial.println();
  Serial.println("Web kapi zili");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Koda Wi-Fi adini ve sifresini yaz");
  }
  Serial.println("Wi-Fi'ye baglaniyor");
  // Kart kendi ağını kurmaz, ev ağına bağlanır
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/ring", handleRing);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop hiç beklemez: uzun bir delay sayfayı dondurur ve Wi-Fi'yi koparabilir.
void loop() {
  checkWifi();
  runMelody();
  server.handleClient();                  // Bekleyen isteği işler
}
