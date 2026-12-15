// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Turkish National Anthem with Buzzer
// ─────────────────────────────────────────
// Press the button and the buzzer plays the first two verses of the
// Turkish National Anthem note by note. A potentiometer in series with the
// buzzer sets the volume. Lyrics: Mehmet Akif Ersoy, music: Osman Zeki
// Ungor.
//
// Pins:
//   D7 -> Play button, other leg to 5V
//   D7 -> 10k resistor to GND (pull-down)
//   D8 -> Potentiometer (volume) to Buzzer +
//   Buzzer - to GND

int buttonPin = 7;   // Play button
int buzzer = 8;      // Buzzer output pin

// Note frequencies (Hz). A trailing "d" means sharp (ad = A#), 2 and 3 are higher octaves
int a = 440, ad = 466, b = 494, c = 523, cd = 554, d = 587, dd = 622, e = 659, f = 698;
int fd = 740, g = 784, gd = 830, a2 = 880, ad2 = 932, b2 = 988, c2 = 1046, cd2 = 1108;
int d2 = 1174, dd2 = 1244, e2 = 1318, f2 = 1396, fd2 = 1480, g2 = 1568, gd2 = 1660;
int a3 = 1760;

void setup() {
  pinMode(buttonPin, INPUT);   // Button input (pull-down)
  pinMode(buzzer, OUTPUT);
}

void loop() {
  if (digitalRead(buttonPin)) {   // Button pressed?
    playSong();                   // Play the anthem start to end
  }
}

// Each tone() starts a note and the delay() after it is the note length (ms). noTone() adds a short
// rest.
void playSong() {
  // Verse 1
  // Lyrics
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

  // Lyrics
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

  // Lyrics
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

  // Lyrics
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

  // Lyrics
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

  // "Dir, Lyrics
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

  // Verse 2
  // Lyrics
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

  // Lyrics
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

  // Lyrics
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

  // Lyrics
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

  // Lyrics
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

  // Lyrics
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
