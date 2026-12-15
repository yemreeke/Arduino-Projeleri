// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 OLED Hava Durumu: Open-Meteo'dan Şehrinin Havası Simgeyle Ekranda
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır, anahtar istemeyen Open-Meteo
// servisinden şehrinin anlık hava durumunu çeker ve 0,96 inç OLED ekranda
// simgeyle gösterir: güneş, bulut, yağmur, kar, fırtına ya da sis; yanında
// sıcaklık, altta nem ve rüzgâr. Hava 10 dakikada bir yenilenir.
//
// Pinler:
//   D1 (GPIO5)  -> OLED SCL
//   D2 (GPIO4)  -> OLED SDA
//   3V3         -> OLED VCC
//   GND         -> OLED GND

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// OLED, I2C hattıyla iki kablodan konuşur: SDA veriyi, SCL saat sinyalini taşır. D1 ve D2
// ESP8266'nın varsayılan I2C pinleridir.
const uint8_t PIN_SDA = D2;               // GPIO4
const uint8_t PIN_SCL = D1;               // GPIO5

// ============ OLED ============
// 0,96 inç OLED'lerin çoğu 0x3C adresindedir; ekran boş kalırsa 0x3D dene.
const uint8_t OLED_ADDRESS = 0x3C;
const int SCREEN_WIDTH = 128;             // piksel
const int SCREEN_HEIGHT = 64;             // piksel

// ============ KONUM ============
// Şehrinin enlem ve boylamı (burada İstanbul). Haritada şehrine dokunup iki sayıyı
// kopyalayabilirsin. Ekrandaki ad düz Latin harfleriyle yazılır.
const char *const LATITUDE = "41.01";
const char *const LONGITUDE = "28.98";
const char *const CITY_NAME = "ISTANBUL";

// ============ OPEN-METEO ============
// Open-Meteo anahtar istemez. Cevap küçük kalsın diye yalnız anlık (current) dört değer istenir.
const char *const API_URL = "http://api.open-meteo.com/v1/forecast";
const char *const API_FIELDS = "temperature_2m,relative_humidity_2m,wind_speed_10m,weather_code";
const unsigned long UPDATE_MS = 10UL * 60 * 1000;  // 10 dakika
const unsigned long RETRY_MS = 60UL * 1000;        // Hata olursa

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
bool oledFound = false;
bool haveWeather = false;
float temperature = 0;
int humidity = 0;
float windSpeed = 0;
int weatherCode = 0;
int lastError = 0;
unsigned long nextFetch = 0;
bool wifiUp = false;
bool hintDone = false;

// WMO hava kodunu altı simgeden birine çevirir. 0 açık, 1-3 bulutlu, 45-48 sis, 51-67 ve 80-82
// yağmur, 71-77 ve 85-86 kar, 95 ve üstü fırtına.
enum Icon { ICON_SUN, ICON_CLOUD, ICON_FOG, ICON_RAIN, ICON_SNOW, ICON_STORM };
Icon iconFor(int code) {
  if (code == 0) return ICON_SUN;
  if (code <= 3) return ICON_CLOUD;
  if (code == 45 || code == 48) return ICON_FOG;
  if ((code >= 51 && code <= 67) || (code >= 80 && code <= 82)) return ICON_RAIN;
  if ((code >= 71 && code <= 77) || code == 85 || code == 86) return ICON_SNOW;
  if (code >= 95) return ICON_STORM;
  return ICON_CLOUD;
}

// Simgeyi hazır şekillerden çizer: daire, çizgi ve üçgen. (x, y) simgenin merkezidir.
void drawCloud(int x, int y) {
  display.fillCircle(x - 11, y + 3, 6, SSD1306_WHITE);
  display.fillCircle(x, y - 2, 9, SSD1306_WHITE);
  display.fillCircle(x + 11, y + 3, 6, SSD1306_WHITE);
  display.fillRect(x - 11, y + 3, 23, 7, SSD1306_WHITE);
}

void drawIcon(Icon icon, int x, int y) {
  if (icon == ICON_SUN) {
    display.fillCircle(x, y, 8, SSD1306_WHITE);
    for (int i = 0; i < 8; i++) {
      float a = i * PI / 4;
      display.drawLine(x + cos(a) * 11, y + sin(a) * 11, x + cos(a) * 15, y + sin(a) * 15, SSD1306_WHITE);
    }
  } else if (icon == ICON_FOG) {
    for (int i = 0; i < 4; i++) {
      display.drawFastHLine(x - 14 + (i % 2) * 4, y - 9 + i * 6, 24, SSD1306_WHITE);
    }
  } else {
    drawCloud(x, y - 4);
    if (icon == ICON_RAIN) {
      for (int i = 0; i < 3; i++) {
        display.drawLine(x - 6 + i * 7, y + 9, x - 9 + i * 7, y + 15, SSD1306_WHITE);
      }
    } else if (icon == ICON_SNOW) {
      for (int i = 0; i < 3; i++) {
        display.fillCircle(x - 7 + i * 7, y + 12 + (i % 2) * 3, 1, SSD1306_WHITE);
      }
    } else if (icon == ICON_STORM) {
      display.fillTriangle(x + 1, y + 7, x - 5, y + 14, x, y + 14, SSD1306_WHITE);
      display.fillTriangle(x - 1, y + 13, x + 4, y + 13, x - 3, y + 20, SSD1306_WHITE);
    }
  }
}

// Ekranı baştan çizer: üstte şehir, solda simge, sağda büyük sıcaklık, altta nem ve rüzgâr.
void drawWeather() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(CITY_NAME);
  drawIcon(iconFor(weatherCode), 22, 30);
  // -12 gibi üç karakterli sıcaklık da sığsın diye o zaman yazı bir boy küçülür.
  String degrees = String(lround(temperature));
  display.setTextSize(degrees.length() <= 2 ? 3 : 2);
  display.setCursor(50, 18);
  display.print(degrees);
  display.setTextSize(1);
  display.write(247);
  display.print("C");
  display.setCursor(0, 56);
  display.print(humidity);
  display.print("%");
  display.setCursor(64, 56);
  display.print(lround(windSpeed));
  display.print(" km/h");
  display.display();
}

// Veri gelene kadar ekranda bekleme yazısı; istek başarısız olursa hata kodu da yazar.
void drawWaiting() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(4, 18);
  display.print(wifiUp ? "API" : "Wi-Fi");
  if (lastError != 0) {
    display.setTextSize(1);
    display.setCursor(4, 48);
    display.print("HTTP ");
    display.print(lastError);
  }
  display.display();
}

// Open-Meteo'ya sorar ve cevabı okur. GET cevap gelene kadar bekler (genelde yarım saniyeden az).
// Başarılıysa dört değeri kaydeder ve true döner.
bool fetchWeather() {
  String url = API_URL;
  url += "?latitude=";
  url += LATITUDE;
  url += "&longitude=";
  url += LONGITUDE;
  url += "&current=";
  url += API_FIELDS;

  WiFiClient client;
  HTTPClient http;
  http.begin(client, url);
  int code = http.GET();
  if (code != HTTP_CODE_OK) {
    http.end();
    lastError = code;
    Serial.print("Hava durumu alinamadi, kod: ");
    Serial.println(code);
    return false;
  }
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, http.getString());
  http.end();
  if (error) {
    lastError = code;
    Serial.println("Cevap okunamadi");
    return false;
  }
  JsonObject current = doc["current"];
  temperature = current["temperature_2m"];
  humidity = current["relative_humidity_2m"];
  windSpeed = current["wind_speed_10m"];
  weatherCode = current["weather_code"];
  lastError = 0;
  Serial.print("Hava: ");
  Serial.print(temperature, 1);
  Serial.print(" C, ");
  Serial.print(humidity);
  Serial.print(" %, ");
  Serial.print(windSpeed, 1);
  Serial.print(" km/h, WMO ");
  Serial.println(weatherCode);
  return true;
}

// Zamanı gelince havayı yeniler: başarılıysa 10 dakika, hata olursa 1 dakika sonra yeniden sorar.
void updateWeather() {
  if (!wifiUp || millis() < nextFetch) {
    return;
  }
  if (fetchWeather()) {
    haveWeather = true;
    nextFetch = millis() + UPDATE_MS;
    drawWeather();
  } else {
    nextFetch = millis() + RETRY_MS;
    if (!haveWeather) {
      drawWaiting();
    }
  }
}

// Bağlantıyı izler: kurulunca ve kopunca haber verir. ESP8266 kopan ağa kendiliğinden yeniden
// bağlanır.
void checkWifi() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (up && !wifiUp) {
    hintDone = true;
    Serial.println("Wi-Fi baglandi");
  } else if (!up && wifiUp) {
    Serial.println("Wi-Fi koptu. Yeniden baglaniyor");
  }
  if (up != wifiUp && !haveWeather) {
    wifiUp = up;
    drawWaiting();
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
  Serial.println("Hava durumu ekrani");
  // I2C hattını başlatır ve OLED'in adresine seslenir: cevap gelirse ekran bağlıdır.
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.beginTransmission(OLED_ADDRESS);
  oledFound = Wire.endTransmission() == 0;
  if (!oledFound) {
    Serial.println("Ekran bulunamadi. SDA ve SCL kablolarini kontrol et");
  }
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  display.setTextColor(SSD1306_WHITE);
  drawWaiting();
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Koda Wi-Fi adini ve sifresini yaz");
  }
  Serial.println("Wi-Fi'ye baglaniyor");
  // Kart kendi ağını kurmaz, ev ağına bağlanır
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

// loop yalnız bakar ve gerekeni yapar; bekleme yalnız hava sorulurken olur, 10 dakikada bir.
void loop() {
  checkWifi();
  updateWeather();
}
