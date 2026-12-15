// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Buzzer İle İstiklal Marşı
// ─────────────────────────────────────────
// Butona basınca buzzer İstiklal Marşı'nın ilk iki kıtasını nota nota
// çalar. Buzzer'a seri bağlı potansiyometre ses seviyesini ayarlar. Söz:
// Mehmet Akif Ersoy, beste: Osman Zeki Üngör.
//
// Pinler:
//   D7 -> Oynat butonu, diğer ucu 5V
//   D7 -> 10k direnç -> GND (pull-down)
//   D8 -> Potansiyometre (ses) -> Buzzer +
//   Buzzer - ucu GND'ye

int buttonPin = 7;   // Oynat butonu
int buzzer = 8;      // Buzzer çıkış pini

// Nota frekansları (Hz). Sondaki "d" diyez demek (ad = A#), 2 ve 3 üst oktavlar
int a = 440, ad = 466, b = 494, c = 523, cd = 554, d = 587, dd = 622, e = 659, f = 698;
int fd = 740, g = 784, gd = 830, a2 = 880, ad2 = 932, b2 = 988, c2 = 1046, cd2 = 1108;
int d2 = 1174, dd2 = 1244, e2 = 1318, f2 = 1396, fd2 = 1480, g2 = 1568, gd2 = 1660;
int a3 = 1760;

void setup() {
  pinMode(buttonPin, INPUT);   // Buton girişi (pull-down)
  pinMode(buzzer, OUTPUT);
}

void loop() {
  if (digitalRead(buttonPin)) {   // Butona basıldı mı?
    playSong();                   // Marşı baştan sona çal
  }
}

// Her tone() bir notayı başlatır, ardındaki delay() notanın süresidir (ms). noTone() kısa bir es
// verir.
void playSong() {
  // 1. kıta
  // "Korkma sönmez bu şafak"
  tone(buzzer, c);
  delay(800);
  tone(buzzer, f);
  delay(800);
  tone(buzzer, g);
  delay(800);
  tone(buzzer, gd);
  delay(800);
  tone(buzzer, e);
  delay(400);
  tone(buzzer, g);
  delay(200);
  tone(buzzer, f);
  delay(1600);
  noTone(buzzer);
  delay(300);

  // "Larda yüzen al sancak"
  tone(buzzer, f);
  delay(800);
  tone(buzzer, ad2);
  delay(800);
  tone(buzzer, c2);
  delay(800);
  tone(buzzer, cd2);
  delay(800);
  tone(buzzer, a2);
  delay(400);
  tone(buzzer, c2);
  delay(200);
  tone(buzzer, ad2);
  delay(1600);

  // "Sönmeden yurdumun üstünde tüten en son ocak, o be"
  tone(buzzer, c2);
  delay(200);
  tone(buzzer, ad2);
  delay(200);
  tone(buzzer, c2);
  delay(200);
  tone(buzzer, g);
  delay(400);
  noTone(buzzer);
  delay(100);
  tone(buzzer, g);
  delay(400);
  tone(buzzer, ad);
  delay(200);
  tone(buzzer, gd);
  delay(400);
  tone(buzzer, e);
  delay(200);
  tone(buzzer, f);
  delay(400);
  tone(buzzer, g);
  delay(200);
  tone(buzzer, gd);
  delay(400);
  tone(buzzer, ad);
  delay(200);
  tone(buzzer, c2);
  delay(400);
  tone(buzzer, cd2);
  delay(200);
  tone(buzzer, dd2);
  delay(400);
  tone(buzzer, f2);
  delay(200);
  tone(buzzer, dd2);
  delay(400);

  // "Nim milletimin"
  tone(buzzer, dd);
  delay(200);
  tone(buzzer, d);
  delay(200);
  tone(buzzer, dd);
  delay(200);
  tone(buzzer, c2);
  delay(800);
  tone(buzzer, ad);
  delay(800);
  tone(buzzer, gd);
  delay(1600);

  // "Yıldızıdır, parlayacak; o benim"
  tone(buzzer, c);
  delay(200);
  tone(buzzer, b);
  delay(200);
  tone(buzzer, c);
  delay(200);
  tone(buzzer, g);
  delay(800);
  tone(buzzer, c);
  delay(800);
  tone(buzzer, c2);
  delay(800);
  tone(buzzer, ad);
  delay(200);
  tone(buzzer, gd);
  delay(200);
  tone(buzzer, g);
  delay(400);
  tone(buzzer, gd);
  delay(200);
  tone(buzzer, f);
  delay(800);

  // "Dir, o benim milletimindir ancak"
  tone(buzzer, f2);
  delay(800);
  tone(buzzer, dd2);
  delay(200);
  tone(buzzer, cd2);
  delay(400);
  tone(buzzer, c2);
  delay(200);
  tone(buzzer, ad);
  delay(400);
  tone(buzzer, gd);
  delay(200);
  tone(buzzer, g);
  delay(400);
  tone(buzzer, f);
  delay(200);
  tone(buzzer, c2);
  delay(400);
  tone(buzzer, c);
  delay(800);
  tone(buzzer, f);
  delay(1600);

  // 2. kıta
  // "Çatma, kurban olayım"
  tone(buzzer, c);
  delay(800);
  tone(buzzer, f);
  delay(800);
  tone(buzzer, g);
  delay(800);
  tone(buzzer, gd);
  delay(800);
  tone(buzzer, e);
  delay(400);
  tone(buzzer, g);
  delay(200);
  tone(buzzer, f);
  delay(1600);
  noTone(buzzer);
  delay(300);

  // "Çehreni ey nazlı hilal"
  tone(buzzer, f);
  delay(800);
  tone(buzzer, ad2);
  delay(800);
  tone(buzzer, c2);
  delay(800);
  tone(buzzer, cd2);
  delay(400);
  tone(buzzer, ad2);
  delay(400);
  tone(buzzer, a2);
  delay(400);
  tone(buzzer, c2);
  delay(400);
  tone(buzzer, ad2);
  delay(800);

  // "Kahraman ırkıma bir gül! Ne bu şiddet, bu celal? Sana"
  tone(buzzer, c2);
  delay(200);
  tone(buzzer, ad2);
  delay(200);
  tone(buzzer, c2);
  delay(200);
  tone(buzzer, g);
  delay(400);
  noTone(buzzer);
  delay(100);
  tone(buzzer, g);
  delay(400);
  tone(buzzer, ad);
  delay(200);
  tone(buzzer, gd);
  delay(400);
  tone(buzzer, e);
  delay(200);
  tone(buzzer, f);
  delay(400);
  tone(buzzer, g);
  delay(200);
  tone(buzzer, gd);
  delay(400);
  tone(buzzer, ad);
  delay(200);
  tone(buzzer, c2);
  delay(400);
  tone(buzzer, cd2);
  delay(200);
  tone(buzzer, dd2);
  delay(400);
  tone(buzzer, f2);
  delay(200);
  tone(buzzer, dd2);
  delay(400);

  // "Olmaz dökülen"
  tone(buzzer, dd);
  delay(200);
  tone(buzzer, d);
  delay(200);
  tone(buzzer, dd);
  delay(200);
  tone(buzzer, c2);
  delay(800);
  tone(buzzer, ad);
  delay(800);
  tone(buzzer, gd);
  delay(1600);

  // "Kanlarımız sonra helal. Hakkıdır"
  tone(buzzer, c);
  delay(200);
  tone(buzzer, b);
  delay(200);
  tone(buzzer, c);
  delay(200);
  tone(buzzer, g);
  delay(800);
  tone(buzzer, c);
  delay(800);
  tone(buzzer, c2);
  delay(800);
  tone(buzzer, ad);
  delay(200);
  tone(buzzer, gd);
  delay(200);
  tone(buzzer, g);
  delay(400);
  tone(buzzer, gd);
  delay(200);
  tone(buzzer, f);
  delay(800);

  // "Hakk'a tapan milletimin istiklal"
  tone(buzzer, f2);
  delay(800);
  tone(buzzer, dd2);
  delay(200);
  tone(buzzer, cd2);
  delay(400);
  tone(buzzer, c2);
  delay(200);
  tone(buzzer, ad);
  delay(400);
  tone(buzzer, gd);
  delay(200);
  tone(buzzer, g);
  delay(400);
  tone(buzzer, f);
  delay(200);
  tone(buzzer, c2);
  delay(400);
  tone(buzzer, c);
  delay(800);
  tone(buzzer, f);
  delay(1600);
  noTone(buzzer);
}
