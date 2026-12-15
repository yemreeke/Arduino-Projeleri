int sure = 3; //Wait time at each step
#define IN1 11 //Set
#define IN2 10 //the
#define IN3 9  //motor
#define IN4 8  //driver
void setup() {
  pinMode(IN1, OUTPUT); //pins
  pinMode(IN2, OUTPUT); //as
  pinMode(IN3, OUTPUT); //outputs
  pinMode(IN4, OUTPUT); //here
}
void loop() {
  // 512 steps are one full 360 degree turn.
  SaatYonu(512); //Clockwise, 512 steps
  delay(1000);
  SaatTersYonu(512);//Counterclockwise, 512 steps
  delay(1000);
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
