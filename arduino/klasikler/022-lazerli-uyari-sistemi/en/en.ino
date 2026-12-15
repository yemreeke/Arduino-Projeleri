int BuzzerPin=9;
int Led=8;
int LDR_Deger=0;
void setup(){
  pinMode(BuzzerPin,OUTPUT);  
  pinMode(Led,OUTPUT);
  pinMode(A0,INPUT);
}
void loop(){
  LDR_Deger=analogRead(A0);//Read the LDR value
  if(LDR_Deger<300){  //If it is below 300
    digitalWrite(Led,HIGH);   //LED on
    digitalWrite(BuzzerPin,HIGH); //Buzzer on
  }
  else{   //Otherwise turn them off
    digitalWrite(Led,LOW);   
    digitalWrite(BuzzerPin,LOW);
  }
}
