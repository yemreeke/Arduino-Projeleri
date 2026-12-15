#include "SevSeg.h"
#include <virtuabotixRTC.h>
virtuabotixRTC Saat(A0, A1, A2);
SevSeg ekran;
unsigned long sure = millis();
void setup() {
  byte basamak = 4;
  byte digitPin[] = {2, 3, 4, 5};
  byte segmentPin[] = {6, 7, 8, 9, 10, 11, 12, 13};
  byte tur = COMMON_CATHODE; //COMMON_CATHODE or COMMON_ANODE
  bool direnc = false;
  bool otosure = false;
  bool sifirlar = true;// Set to false to hide.
  ekran.begin(tur, basamak, digitPin, segmentPin, direnc, otosure, sifirlar);
  ekran.setBrightness(90); //Display brightness
  // seconds, minutes, hours, day of week, day of month, month, year
  //Saat.setDS1302Time(50, 02, 21, 7, 7, 2, 2021);
}
void loop() {
  if (millis() - sure >= 1000) {
    sure = millis();
    Saat.updateTime(); // Update the clock
    int saat = Saat.hours * 100 + Saat.minutes; //Read and calculate the time
    ekran.setNumber(saat, 2); //puts a dot at the 2nd position
  }
  ekran.refreshDisplay();
}
