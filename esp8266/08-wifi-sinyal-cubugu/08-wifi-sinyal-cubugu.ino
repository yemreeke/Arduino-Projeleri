// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Wi-Fi Sinyal Gücü Çubuğu: NodeMCU ve 5 LED ile Evde En İyi Wi-Fi Noktasını Bul
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır ve modemin sinyal gücünü beş LED'lik bir
// çubukta gösterir; telefondaki Wi-Fi simgesi gibi. Kartı taşınabilir şarj
// cihazına tak ve evde dolaş: ne kadar çok LED yanarsa o nokta o kadar
// iyidir. Kart ağı ararken ilk LED yanıp söner.
//
// Pinler:
//   D7 D6 D5 D2 D1 -> 220 ohm direnç -> 1-5. LED anot
//   GND            -> beş LED'in katodu (eksi hattı)

#include <ESP8266WiFi.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// Çubuğun beş LED'i, birinciden beşinciye. D3, D4 ve D8 kart açılırken özel görev yapar; o yüzden
// kullanılmadı.
const uint8_t BAR_PINS[] = {D7, D6, D5, D2, D1};
const uint8_t BAR_COUNT = 5;

// ============ SİNYAL SEVİYELERİ ============
// Sinyal gücü dBm ile ölçülür ve eksi bir sayıdır: sıfıra ne kadar yakınsa o kadar güçlüdür.
// Sinyalin ulaştığı her seviye bir LED daha yakar.
const int LEVEL_DBM[] = {-90, -80, -70, -60, -50};
const unsigned long MEASURE_MS = 500;     // ms

float signalDbm = -100;                   // dBm
unsigned long lastMeasure = 0;
bool blinkOn = false;
bool wifiUp = false;
bool hintDone = false;

// Çubuğun ilk LED'lerini yakar, kalanını söndürür.
void showBars(uint8_t count) {
  for (uint8_t i = 0; i < BAR_COUNT; i++) {
    digitalWrite(BAR_PINS[i], i < count ? HIGH : LOW);
  }
}

// Beklemeden, saniyede iki kez çalışır. Bağlantı yoksa ilk LED yanıp söner. Bağlantı varsa sinyali
// okur, çubuk titremesin diye yumuşatır ve ulaşılan her seviye için bir LED yakar.
void measure() {
  if (millis() - lastMeasure < MEASURE_MS) {
    return;
  }
  lastMeasure = millis();
  if (!wifiUp) {
    blinkOn = !blinkOn;
    showBars(blinkOn ? 1 : 0);
    return;
  }
  int rssi = WiFi.RSSI();
  // Yeni ölçüm yüzde 30, eski ortalama yüzde 70 sayılır.
  signalDbm = signalDbm * 0.7f + rssi * 0.3f;
  int level = lround(signalDbm);
  uint8_t bars = 0;
  for (uint8_t i = 0; i < BAR_COUNT; i++) {
    if (level >= LEVEL_DBM[i]) {
      bars++;
    }
  }
  showBars(bars);
  Serial.print("Sinyal: ");
  Serial.print(rssi);
  Serial.print(" dBm  ");
  Serial.print(bars);
  Serial.println("/5");
}

// Bağlantıyı izler: kurulunca ve kopunca haber verir. ESP8266 kopan ağa kendiliğinden yeniden
// bağlanır.
void checkWifi() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (up && !wifiUp) {
    hintDone = true;
    signalDbm = WiFi.RSSI();
    Serial.println("Wi-Fi baglandi");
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
  for (uint8_t i = 0; i < BAR_COUNT; i++) {
    pinMode(BAR_PINS[i], OUTPUT);
  }
  showBars(0);                            // LED'ler sönük başlasın
  Serial.println();
  Serial.println("Wi-Fi sinyal cubugu");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Koda Wi-Fi adini ve sifresini yaz");
  }
  Serial.println("Wi-Fi'ye baglaniyor");
  // Kart kendi ağını kurmaz, ev ağına bağlanır
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

// loop hiç beklemez: iki iş de yalnız saate bakar.
void loop() {
  checkWifi();
  measure();
}
