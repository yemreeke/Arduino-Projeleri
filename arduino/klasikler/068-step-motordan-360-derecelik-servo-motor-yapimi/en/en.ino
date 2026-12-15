int Adim = 2048 / 4; // Steps needed for one full turn
int guncelDerece = 0; // Starting angle 0
float birDerecedekiAdim = Adim / 360.0; // 1,4222
int sure = 3; // Wait time at each step
#define IN1 11 //the
#define IN2 10 //driver
#define IN3 9
#define IN4 8
void setup() {
  pinMode(IN1, OUTPUT); //pins
  pinMode(IN2, OUTPUT); //as
  pinMode(IN3, OUTPUT); //outputs
  pinMode(IN4, OUTPUT); //here
}
void loop() {
  DereceAyarla(0);  //Move to 0 degrees
  delay(2000);  // wait 2 s
  DereceAyarla(90); //Move to 90 degrees
  delay(2000); 
  DereceAyarla(45); //Move to 45 degrees
  delay(2000);
  DereceAyarla(180);//Move to 180 degrees
  delay(2000);
  DereceAyarla(135);//Move to 135 degrees
  delay(2000);
  DereceAyarla(360);//Move to 360 degrees
  delay(5000);  //wait 5 s
}
void DereceAyarla(int derece) {
  if (derece >= 0 && derece <= 360) { // If the angle is between 0 and 360
    if (derece > guncelDerece) {  // Clockwise if the new angle is larger
      float fark = derece - guncelDerece; // calculate the angle difference
      //Multiply the steps per degree by the angle difference
      SaatYonu(int(fark * birDerecedekiAdim)); // and move that many steps.
      guncelDerece = derece; // store the new angle as the current angle.
    }
    else if (derece < guncelDerece) { //Counterclockwise if the new angle is smaller
      float fark = guncelDerece - derece; // calculate the angle difference
      //Multiply the steps per degree by the angle difference
      SaatTersYonu(int(fark * birDerecedekiAdim));// and move that many steps.
      guncelDerece = derece;// store the new angle as the current angle.
    }
  }
}
void SaatYonu(int adimSayisi) {
  for (int i = 0; i < adimSayisi; i++) {
    digitalWrite(IN4, HIGH);
    delay(sure);
    digitalWrite(IN4, LOW);
    digitalWrite(IN3, HIGH);
    delay(sure);
    digitalWrite(IN3, LOW);
    digitalWrite(IN2, HIGH);
    delay(sure);
    digitalWrite(IN2, LOW);
    digitalWrite(IN1, HIGH);
    delay(sure);
    digitalWrite(IN1, LOW);
  }
}
void SaatTersYonu(int adimSayisi) {
  for (int i = 0; i < adimSayisi; i++) {
    digitalWrite(IN1, HIGH);
    delay(sure);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    delay(sure);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    delay(sure);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    delay(sure);
    digitalWrite(IN4, LOW);
  }
}
