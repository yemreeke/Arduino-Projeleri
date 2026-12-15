int echoPin = 6;
int trigPin = 7;
int maksimum=20; //Maximum set to 20 cm
int mesafe;
int led1=8;
int led2=9;
int buzzerPin=10;
void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(led1,OUTPUT);
  pinMode(led2,OUTPUT);
}
void loop() {
  mesafe = MesafeOlc(); // between 0 and 20 cm
  if(mesafe==maksimum){  //Safe
    digitalWrite(led1,HIGH);
    digitalWrite(led2,LOW);
  }
  else{   //Risky
    digitalWrite(led1,LOW);
    tone(buzzerPin,70);
    digitalWrite(led2,HIGH);
    delay(mesafe*10);
    noTone(buzzerPin);
    digitalWrite(led2,LOW);
    delay(mesafe*10);
  }
}

int MesafeOlc(){
  digitalWrite(trigPin,HIGH); //Power on
  delayMicroseconds(10); //Wait 10
  digitalWrite(trigPin,LOW); //Power off
  unsigned long sure = pulseIn(echoPin, HIGH);
  int mesafeOlc = sure*0.034/2;
  if(mesafeOlc>maksimum)
    mesafeOlc= maksimum;
  return mesafeOlc;
}
