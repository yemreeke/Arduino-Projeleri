int LedPin=7;
int PirPin=8;
int Hareket;
void setup() {
  pinMode(LedPin,OUTPUT); //LED output
  pinMode(PirPin,INPUT);//Sensor input
}
void loop() { 
  Hareket = digitalRead(PirPin); //Read
  if(Hareket==HIGH){
    digitalWrite(LedPin,HIGH); //LED on
    delay(1000); //Wait 1 s
  }
  else{
    digitalWrite(LedPin,LOW); //LED off
  }
}
