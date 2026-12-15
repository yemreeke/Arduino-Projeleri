// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Su Geçirmez Termometre: DS18B20 Probuyla Çayın, Akvaryumun ve Banyo Suyunun Sıcaklığı OLED'de ve Telefonda
// ─────────────────────────────────────────
// NodeMCU su geçirmez DS18B20 probuyla çayın, akvaryumun ya da banyo
// suyunun sıcaklığını ölçer. Sıcaklık 0,96 inç OLED ekranda büyük
// rakamlarla görünür; altında açılıştan beri ölçülen en düşük ve en yüksek
// değer durur. Aynı veriler ev Wi-Fi'sindeki bir web sayfasında her saniye
// yenilenir.
//
// Pinler:
//   D5 (GPIO14) -> DS18B20 DATA, 4.7 kOhm
//   3V3         -> DS18B20 VCC, 4.7 kOhm, OLED VCC
//   GND         -> DS18B20 GND, OLED GND
//   D1 (GPIO5)  -> OLED SCL
//   D2 (GPIO4)  -> OLED SDA

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// DS18B20 tek veri teliyle konuşur (1-Wire). Probun kırmızı teli VCC, siyahı GND, sarısı DATA'dır.
// DATA hattı 4.7 kOhm dirençle 3V3'e çekilmezse sensör bulunamaz ya da -127 okunur.
const uint8_t PIN_PROBE = D5;             // GPIO14
const uint8_t PIN_SDA = D2;               // GPIO4
const uint8_t PIN_SCL = D1;               // GPIO5
const uint8_t OLED_ADDRESS = 0x3C;
const int SCREEN_WIDTH = 128;             // piksel
const int SCREEN_HEIGHT = 64;             // piksel

// ============ ÖLÇÜM ============
// 12 bitlik ölçüm 750 ms sürer. Kod beklemez: ölçümü başlatır, bir saniye sonra sonucu alır ve
// hemen yenisini başlatır.
const unsigned long READ_MS = 1000;       // ms

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Su Geçirmez Termometre";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:24px;margin:0 0 24px}
p{font-size:72px;font-weight:bold;margin:0 0 20px;color:#fb923c}
p.m{font-size:32px;color:#94a3b8}
b{color:#38bdf8}
i{font-style:normal;color:#f87171}
</style></head><body>)rawliteral";

// Sayfanın betiği: her saniye karttan /value adresini ister ve 64.5 21.3 78.1 gibi kısa bir metin
// alır: sıcaklık, en düşük ve en yüksek değer. Sensör okunamıyorsa cevap bir çizgidir.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
var p=t.split(' ');
document.getElementById('t').textContent=p[0];
document.getElementById('n').textContent=p[1]||'-';
document.getElementById('x').textContent=p[2]||'-';
})},1000);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
OneWire oneWire(PIN_PROBE);
DallasTemperature probe(&oneWire);
float temperature = 0;                    // C
float lowest = 0;                         // C
float highest = 0;                        // C
bool sensorOk = false;
bool hasRange = false;
unsigned long lastRequest = 0;
bool wifiUp = false;
bool hintDone = false;

// Ekranı baştan çizer: ortada büyük sıcaklık, altta aşağı okla en düşük, yukarı okla en yüksek
// değer. Sensör okunamıyorsa sıcaklık yerine soru işareti çıkar.
void drawScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("DS18B20");
  display.setTextSize(3);
  display.setCursor(0, 18);
  if (sensorOk) {
    display.print(temperature, 1);
  } else {
    display.print("?");
  }
  display.setTextSize(2);
  display.setCursor(104, 18);
  display.write(247);
  display.print("C");
  if (hasRange) {
    display.fillTriangle(0, 52, 8, 52, 4, 60, SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(12, 53);
    display.print(lowest, 1);
    display.fillTriangle(66, 60, 74, 60, 70, 52, SSD1306_WHITE);
    display.setCursor(78, 53);
    display.print(highest, 1);
  }
  display.display();
}

// Her saniye bir önceki ölçümün sonucunu alır ve yeni ölçümü başlatır. Sensör yoksa ya da tel
// koptuysa kütüphane -127 döndürür; bu değer gösterilmez.
void readSensor() {
  if (millis() - lastRequest < READ_MS) {
    return;
  }
  float t = probe.getTempCByIndex(0);
  probe.requestTemperatures();
  lastRequest = millis();
  if (t == DEVICE_DISCONNECTED_C) {
    if (sensorOk) {
      Serial.println("Sensor okunamadi");
    }
    sensorOk = false;
    drawScreen();
    return;
  }
  sensorOk = true;
  temperature = t;
  // İlk geçerli ölçüm en düşük ve en yüksek değerin başlangıcıdır.
  if (!hasRange || t < lowest) {
    lowest = t;
  }
  if (!hasRange || t > highest) {
    highest = t;
  }
  hasRange = true;
  Serial.print("Sicaklik: ");
  Serial.print(temperature, 1);
  Serial.println(" C");
  drawScreen();
}

// Üç değeri tek metinde birleştirir: 64.5 21.3 78.1. Sensör okunamıyorsa bir çizgi.
String valueText() {
  if (!sensorOk) {
    return "-";
  }
  String text = String(temperature, 1);
  text += " ";
  text += String(lowest, 1);
  text += " ";
  text += String(highest, 1);
  return text;
}

// Sayfayı o anki değerlerle kurar ve tarayıcıya gönderir; sonrasını betik günceller.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p><span id=\"t\">";
  html += sensorOk ? String(temperature, 1) : String("-");
  html += "</span> &deg;C</p><p class=\"m\"><b>&darr;</b> <span id=\"n\">";
  html += sensorOk ? String(lowest, 1) : String("-");
  html += "</span> &nbsp; <i>&uarr;</i> <span id=\"x\">";
  html += sensorOk ? String(highest, 1) : String("-");
  html += "</span></p>";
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
  Serial.println();
  Serial.println("Su gecirmez termometre");
  Wire.begin(PIN_SDA, PIN_SCL);
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  display.setTextColor(SSD1306_WHITE);
  // Kütüphane ölçüm bitene kadar beklemesin; loop serbest kalır, sayfa takılmaz.
  probe.begin();
  probe.setResolution(12);
  probe.setWaitForConversion(false);
  if (probe.getDeviceCount() == 0) {
    Serial.println("Sensor bulunamadi. 4,7 kOhm direnci kontrol et");
  }
  probe.requestTemperatures();
  lastRequest = millis();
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
