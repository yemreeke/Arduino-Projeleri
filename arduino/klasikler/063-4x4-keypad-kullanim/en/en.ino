//Keypad library and setup
#include <Keypad.h>
#define Satir 4
#define Sutun 4
char key[Satir][Sutun] = {
  {'1', '2', '3','A'},
  {'4', '5', '6','B'},
  {'7', '8', '9','C'},
  {'*', '0', '#','D'}
};
byte SatirPin[Satir] = {9,8, 7, 6};
byte SutunPin[Sutun] = {5,4, 3, 2};
Keypad Tus = Keypad(makeKeymap(key), SatirPin, SutunPin, Satir, Sutun);
char basilanTus;
void setup() {
  Serial.begin(9600);
}
void loop() {
  basilanTus = Tus.getKey(); //Store the pressed key.
  if (basilanTus != NO_KEY ) {  //Show the key if one was pressed.
    Serial.print("Pressed key:");
    Serial.println(basilanTus);
  }
}
