#include <LedControl.h>
#include<EEPROM.h>

#define DIN 12
#define CS 11
#define CLK 10

LedControl mat(DIN,CLK,CS,1);


bool array[64]; 


void setup() {
  // put your setup code here, to run once:
Serial.begin(9600);
mat.shutdown(0,false);
mat.setIntensity(0,1);
for(int i=0;i<64;i++){
  int read = EEPROM.read(i);
  array[i] = read;
}

}

void loop() {
  // put your main code here, to run repeatedly:

/*
01000000
01000000
01000000
01111110
01000010
01000010
01000010
01111110
*/

Draw();

String serial = Serial.readString();
Serial.println(serial);
if(serial != ""){
  Serial.print(".");
  if(serial[0] == 'w'){
    Serial.println("Writing...");
    String fs = serial.substring(1);
    for(int i=0;i<64;i++){
      array[i] = (fs[i] == '0')?false:true;

      EEPROM.write(i,array[i]);
    }

  }
  if(serial[0] == 'x'){
    for(int i=0;i<64;i++){
      EEPROM.write(i,0);
      
    }
    Serial.println("EEPROM CLEARED");
  }
  if(serial[0] == 'r'){
    Serial.println("Reading...");
    for(int i=0;i<64;i++){Serial.print(array[i]);}
    Serial.println("\n");

    for(int i=0;i<64;i++){
      int data = EEPROM.read(i);
      Serial.print(data);
      ((i+1)%8==0)?Serial.println():Serial.print(" ");
    }
  }
}


}


void Draw(){
  for(int y=0;y<8;y++){
    for(int x=0;x<8;x++){
      int idx = y*8+x;
      mat.setLed(0,y,x,array[idx]);
    }

  }
}