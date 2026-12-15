// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Basınç ve Rakım Göstergesi: BMP280 ile Hava Basıncı ve Yükseklik OLED'de ve Telefonda
// ─────────────────────────────────────────
// NodeMCU BMP280 sensörüyle hava basıncını ve sıcaklığı ölçer, basınçtan
// bulunduğun yüksekliği (rakımı) hesaplar. Değerler 0,96 inç OLED ekranda
// görünür; aynı veriler ev Wi-Fi'sindeki bir web sayfasında da iki
// saniyede bir yenilenir.
//
// Pinler:
//   D1 (GPIO5)  -> OLED SCL, BMP280 SCL
//   D2 (GPIO4)  -> OLED SDA, BMP280 SDA
//   3V3         -> OLED VCC, BMP280 VCC
//   GND         -> OLED GND, BMP280 GND

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BMP280.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// OLED ve BMP280 aynı I2C hattını paylaşır: ikisinin SDA'sı D2'ye, SCL'si D1'e gider. Her cihazın
// kendi adresi olduğu için karışmazlar.
const uint8_t PIN_SDA = D2;               // GPIO4
const uint8_t PIN_SCL = D1;               // GPIO5
const uint8_t OLED_ADDRESS = 0x3C;
// Çoğu BMP280 kartının adresi 0x76'dır; sensör bulunamazsa 0x77 dene.
const uint8_t BMP_ADDRESS = 0x76;
const int SCREEN_WIDTH = 128;             // piksel
const int SCREEN_HEIGHT = 64;             // piksel

// ============ ÖLÇÜM ============
// Deniz seviyesindeki hava basıncı (hPa). Rakım bu sayıya göre hesaplanır; hava durumundaki güncel
// değeri yazarsan rakım birkaç metre içinde doğru çıkar.
const float SEA_LEVEL_HPA = 1013.25;
const unsigned long READ_MS = 2000;       // ms

// ============ SAYFA METİNLERİ ============
const char TEXT_TITLE[] = "Basınç ve Rakım";
const char TEXT_NOT_FOUND[] = "Sayfa bulunamadı";

// ============ WEB SAYFASI ============
// Sayfanın değişmeyen üst kısmı: UTF-8 harf kodlaması, telefona uygun genişlik ve görünüm (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:24px;margin:0 0 24px}
p{font-size:56px;font-weight:bold;margin:0 0 16px;color:#38bdf8}
p.a{color:#34d399}
p.t{font-size:40px;color:#fb923c}
</style></head><body>)rawliteral";

// Sayfanın betiği: iki saniyede bir karttan /value adresini ister ve 1008.4 43 21.5 gibi kısa bir
// metin alır: basınç, rakım ve sıcaklık. Sensör okunamıyorsa cevap bir çizgidir.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
var p=t.split(' ');
document.getElementById('p').textContent=p[0];
document.getElementById('a').textContent=p[1]||'-';
document.getElementById('t').textContent=p[2]||'-';
})},2000);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Kapı 80: web'in varsayılanı
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_BMP280 bmp;
float pressure = 0;                       // hPa
float altitude = 0;                       // m
float temperature = 0;                    // C
bool sensorOk = false;
unsigned long lastRead = 0;
bool wifiUp = false;
bool hintDone = false;

// Ekranı baştan çizer: üstte sıcaklık, ortada büyük basınç (hPa), altta dağ simgesiyle rakım.
// Sensör okunamıyorsa basınç yerine soru işareti çıkar.
void drawScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("BMP280");
  if (sensorOk) {
    display.setCursor(86, 0);
    display.print(temperature, 1);
    display.write(247);
    display.print("C");
  }
  display.setTextSize(3);
  display.setCursor(0, 16);
  if (sensorOk) {
    display.print(lround(pressure));
  } else {
    display.print("?");
  }
  display.setTextSize(1);
  display.setCursor(110, 30);
  display.print("hPa");
  display.fillTriangle(0, 63, 8, 47, 16, 63, SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(24, 48);
  if (sensorOk) {
    display.print(lround(altitude));
    display.print(" m");
  }
  display.display();
}

// Sensörü iki saniyede bir okur. readPressure Pascal verir; 100'e bölünce hPa olur. Rakım, basıncın
// deniz seviyesine göre ne kadar düştüğünden hesaplanır.
void readSensor() {
  if (millis() - lastRead < READ_MS) {
    return;
  }
  lastRead = millis();
  float p = bmp.readPressure();
  if (isnan(p)) {
    if (sensorOk) {
      Serial.println("Sensor okunamadi");
    }
    sensorOk = false;
    drawScreen();
    return;
  }
  sensorOk = true;
  pressure = p / 100;
  altitude = bmp.readAltitude(SEA_LEVEL_HPA);
  temperature = bmp.readTemperature();
  Serial.print("Basinc: ");
  Serial.print(pressure, 1);
  Serial.print(" hPa  ");
  Serial.print(altitude, 0);
  Serial.print(" m  ");
  Serial.print(temperature, 1);
  Serial.println(" C");
  drawScreen();
}

// Üç değeri tek metinde birleştirir: 1008.4 43 21.5. Sensör okunamıyorsa bir çizgi.
String valueText() {
  if (!sensorOk) {
    return "-";
  }
  String text = String(pressure, 1);
  text += " ";
  text += lround(altitude);
  text += " ";
  text += String(temperature, 1);
  return text;
}

// Sayfayı o anki değerlerle kurar ve tarayıcıya gönderir; sonrasını betik günceller.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p><span id=\"p\">";
  html += sensorOk ? String(pressure, 1) : String("-");
  html += "</span> hPa</p><p class=\"a\"><span id=\"a\">";
  html += sensorOk ? String(lround(altitude)) : String("-");
  html += "</span> m</p><p class=\"t\"><span id=\"t\">";
  html += sensorOk ? String(temperature, 1) : String("-");
  html += "</span> &deg;C</p>";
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
  Serial.println("Basinc ve rakim");
  Wire.begin(PIN_SDA, PIN_SCL);
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  display.setTextColor(SSD1306_WHITE);
  // Sensörü adresinden başlatır; cevap gelmezse begin false döner. Normal kipte sensör kendi
  // kendine ölçer, filtre kısa dalgalanmaları yumuşatır.
  if (bmp.begin(BMP_ADDRESS)) {
    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL, Adafruit_BMP280::SAMPLING_X2,
                    Adafruit_BMP280::SAMPLING_X16, Adafruit_BMP280::FILTER_X16,
                    Adafruit_BMP280::STANDBY_MS_500);
  } else {
    Serial.println("Sensor bulunamadi. Adresi 0x77 dene");
  }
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
