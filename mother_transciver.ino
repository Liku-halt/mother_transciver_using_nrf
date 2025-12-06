#include <SPI.h>
#include "printf.h"
#include "RF24.h"

#define CE 2
#define CSN 15
//making an object
RF24 hydra(CE,CSN);
//first address 0th and the second address is 1st
uint8_t address[][6]= {"rain0","fall0"};
bool role;
float reading = 0.0;
float got_val = 0;

void setup(){
  Serial.begin(115200);
  while(!hydra.begin()){
    Serial.println("hardware is not responding");
    delay(20);
  }
  hydra.setPALevel(RF24_PA_LOW);
  hydra.setPayloadSize(sizeof(reading));
  //switch the address if this is the reciver
  hydra.openWritingPipe(address[1]);
  //hydra.openReadingPipe(1,address[1]);
  delay(20);
  //uncoment this if this is the reciver
  //hydra.startListening();
  hydra.printPrettyDetails();

}
void loop(){
 reading = analogRead(4);
 send();
 delay(10);

}

void send(){
  hydra.write(&reading,sizeof(reading));

}

void recive(){
  if( hydra.available(&pipe)){
    uint8_t size = hydra.getPayloadSize();
    hydra.read(&got_val,size);
    Serial.print(pipe);
    Serial.print(" message;");
    Serial.println(got_val);
    
  }
}
