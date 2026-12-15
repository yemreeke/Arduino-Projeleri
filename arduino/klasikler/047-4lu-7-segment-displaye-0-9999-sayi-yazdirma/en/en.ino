#include "SevSeg.h"
SevSeg ekran;
int hizSuresi = 80; // refresh interval in milliseconds
unsigned long sure = millis();
int sayi  = 0;
void setup() {
  byte basamak = 4;
  byte digitPin[] = {2, 3, 4, 5};
  byte segmentPin[] = {6, 7, 8, 9, 10, 11, 12, 13};
  byte tur = COMMON_CATHODE; //COMMON_CATHODE or COMMON_ANODE
  bool direnc = false;
  bool otosure = false;
  bool sifirlar = true;// set to false to hide
  ekran.begin(tur, basamak, digitPin, segmentPin, direnc, otosure, sifirlar);
  ekran.setBrightness(90);
}
void loop() {
  if (millis() - sure >= hizSuresi) {
    sure = millis();
    if (sayi == 10000) //Reset to 0 when the number reaches 10000
      sayi = 0;
    ekran.setNumber(sayi);
    sayi++;
  }
  ekran.refreshDisplay();
}
