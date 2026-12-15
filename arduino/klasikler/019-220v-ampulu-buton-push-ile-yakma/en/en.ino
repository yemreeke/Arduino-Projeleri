int Buton = 7;
int Role = 8;
void setup() {
  pinMode(Buton,INPUT);
  pinMode(Role,OUTPUT);
}
void loop() {
  if(digitalRead(Buton)==HIGH){ //When the button is pressed
    digitalWrite(Role,HIGH);//Relay on
  }
  else{ //When the button is released
    digitalWrite(Role,LOW); //Relay off
  }
}
