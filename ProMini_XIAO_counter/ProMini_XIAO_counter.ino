/*
* ProMini_XIAO_counter.ino  
*   
*  It communicates with 1 XIAO SAMD21  by I2C. 
*  It reads the number of pulses counted by one interrupts on the XIAO SAMD21, 
*  computes the difference  with the previous counts and compute Wind speed 
*
*  XIAO interrupt is connected to anemometer
*  The program reads the  XIAO every 60 s and compute the wind speed in m/s. 
*  
 * Hardware:  Pro Mini; 
//  USB Programming cable:   USB mini + FT232RL FTDI USB 3.3V TTL (switch on 3.3)
//  IDE Version: 2.3.3 or higher
//  IDE Setting:
//  On Arduino IDE, select:
//  board: "Arduino Pro or Pro Mini"
//  Processor:  "ATmega328P (3V3, 8MHz)"
//  Port:  That one the system wants
//  Warning:  before uploading this program close all the Serial Monitor windows

 * Paolo Bonelli  31/10/2026  
 */
#include <Wire.h>
#include "LowPower.h"
#define TARGET_ID_1 0x08   //  Slave address XIAO_1  anemometer
int pinXIAO_1 = 5;     // Output pin that is set on HIGH just before Data Request to XIAO_1 (anemometer)
uint16_t ncicli =    0;
uint16_t TotalCount1 =    0;         //  number of counts from XIAO_1 SAMD21 , Interrupt 1
uint16_t TotalCountOld1 = 0;         //  number of previous counts from XIAO_1 SAMD21 , Interrupt 1
uint16_t ntentativi = 0;
uint16_t npulse_1 = 0;
//         
//  Maximum number of loops between two messages. It will be defined at the end of Setup; 

uint16_t ncicliMax = 0;    
byte I2Cflag = 0;

////////////////////////////////////////////////////////////    
byte  ECHO = 0;          // = 1 it's test mode and it prints on serial monitor; 
//                          = 0 it's operative mode with sleep and it doesn't print
///////////////////////////////////////////////////////////////////
void setup() {
  
  pinMode(pinXIAO_1,OUTPUT);
  digitalWrite(pinXIAO_1,LOW);  
  Wire.begin(); // join i2c bus (address optional for master) 
  if(ECHO){
    Serial.begin(115200);
    delay(100);
     Serial.println(F("ProMini_XIAO_counter")); 
  }
//
  if(ECHO)Serial.println(F("Request to XIAO_1"));
  digitalWrite(pinXIAO_1,HIGH);
  altDelay(1);
  digitalWrite(pinXIAO_1,LOW);
//
  Wire.beginTransmission(TARGET_ID_1);
  readXIAO_1();
  npulse_1 = TotalCount1 - TotalCountOld1;
  if(ECHO){
        Serial.print(F("new pulses "));Serial.println(npulse_1);
  }
  TotalCountOld1 = TotalCount1;
  Wire.endTransmission();
//
  altDelay(10);
//
 if(ECHO){
     Serial.println(F("end of setup"));
 }
 ncicliMax = 12;
 if(ECHO)ncicliMax = 4;
}
/////////////////////////////////////////////////////////////////
void loop() {
  ncicli++;  // loop counter
  if(ncicli >= ncicliMax){
// This delay is for setting the right time between two transmission
//  With ncicliMax = 12, SLEEP_4S and altDelay(1200) we can have 60 second
    altDelay(1200);
//  put pin 5 on HIGH in order to advise XIAO_1 that ProMini is asking for data
    if(ECHO)Serial.println(F("Request to XIAO_1"));
    digitalWrite(pinXIAO_1,HIGH);
    altDelay(1);
    digitalWrite(pinXIAO_1,LOW);
    I2Cflag = 0;
//  Start Data transmission from XIAO_1
    Wire.beginTransmission(TARGET_ID_1);
     readXIAO_1();
    Wire.endTransmission();
    npulse_1 = TotalCount1 - TotalCountOld1;
    wind();
    if(ECHO){
               Serial.print(" XIAO1 npulse_1 ");
               Serial.println(npulse_1);
    }
    TotalCountOld1 = TotalCount1;
    }
    altDelay(10);
//
 if(ECHO){
  altDelay(4000);
 }else{
//  The radio and CPU goes to sleep
// The ProMicro goes to sleep for x second. 
/*
  SLEEP_15MS,
  SLEEP_30MS,
  SLEEP_60MS,
  SLEEP_120MS,
  SLEEP_250MS,
  SLEEP_500MS,
  SLEEP_1S,
  SLEEP_2S,
  SLEEP_4S,
  SLEEP_8S,
  SLEEP_FOREVER
 */
    LowPower.powerDown(SLEEP_4S, ADC_OFF, BOD_OFF);
 }
}
