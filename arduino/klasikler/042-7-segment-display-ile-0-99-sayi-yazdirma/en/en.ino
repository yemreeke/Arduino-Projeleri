//Digits C.Cathode   0         1         2         3         4         5         6        7          8         9
int sayilar[] = {0b0111111,0b0000110,0b1011011,0b1001111,0b1100110,0b1101101,0b1111101,0b0000111,0b1111111,0b1101111};
void setup(){
  for (int i=0; i <= 13; i++)
    pinMode(i,OUTPUT);        //Set the pins as outputs
}
void loop(){
  for(int i=0;i<=99;i++){ 
    SayiYaz(i);  //Print the numbers 0 to 99, 200 ms each.
    delay(200);  
  }
}
void SayiYaz(int sayi){
  int birlerBas= sayi%10;    // Get the ones digit of the 2-digit number
  int onlarBas= sayi/10;     // Get the tens digit of the 2-digit number
  SayiYazBirler(birlerBas);  // Show the ones digit on the right display.
  SayiYazOnlar(onlarBas);    // Show the tens digit on the left display.
}
void SayiYazBirler(int sayi){
  for (int pin = 0, Bit = 0; pin <= 6; pin++,Bit++){  //digitalWrite from pin 0 to pin 6
    digitalWrite(pin, bitRead(sayilar[sayi], Bit)); //take the binary pattern at index sayi of the sayilar array
  } //Example for 1: 0b0000110 . Read the bits in order and write 0 (LOW) or 1 (HIGH) to each pin
} // with digitalWrite.  This function shows a single digit.
void SayiYazOnlar(int sayi){
  for (int pin = 7, Bit = 0; pin <= 13; pin++,Bit++){   //same as the function above, but this one is for the
    digitalWrite(pin, bitRead(sayilar[sayi], Bit)); //tens digit, so the pin numbers are different.
  }
}
