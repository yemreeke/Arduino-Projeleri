int LedPin=7,PirPin=8;
int BuzzerPin=9,Hareket;
void setup() {
  pinMode(BuzzerPin,OUTPUT);
  pinMode(LedPin,OUTPUT);
  pinMode(PirPin,INPUT);
}
void loop() { 
  Hareket = digitalRead(PirPin); //Read the value
  if(Hareket==HIGH){ //If there is motion
    digitalWrite(LedPin,HIGH);//LED turned on
    tone(BuzzerPin, 660); //Doorbell
    delay(700);           //Turned on
    tone(BuzzerPin, 550);
    delay(700);
    tone(BuzzerPin, 440); //Doorbell
    delay(700);           //Turned off
    noTone(BuzzerPin);
    digitalWrite(LedPin,LOW);//LED turned off
  }
  delay(500); // wait 0.5 s
}
