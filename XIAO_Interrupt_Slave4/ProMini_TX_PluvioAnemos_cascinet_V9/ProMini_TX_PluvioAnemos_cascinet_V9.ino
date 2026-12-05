/*
* ProMiniLoRa_TX_PluvioAnemos_cascinet_V9.ino  
*   
*  It communicates with 2 XIAO SAMD21  by I2C. 
*  It reads the number of pulses counted by one interrupts on each XIAO SAMD21, 
*  computes the difference  with the previous counts and transmit via LoRa. 
*  The transmission frequency must be the same for both XIAO because the program can't use millis()
*  but it uses the number of loops. It transmits every ncicliMax loops.
*
*  XIAO_1 interrupt is connected to pluviometer
*  XIAO_2 interrupt is connected to anemometer
*  The program reads the two XIAO every 60 s and transmits the variables. 
*  Computed and transmited variables are:
*  Wind speed every 1 min   (m/s)
*  Rainfall amount in the previous  5 min  (mm)
*  Average Wind speed in the previous 10 min  (m/s)
*  Rainfall amount in the prevoius 60 min (mm/h)
*  Cumulated Rainfall (mm)
*  
 * Hardware: Arduino Pro Mini with  LoRa module RFM95; 
 * USB Programming cable:   USB mini + FT232RL FTDI USB 3.3V TTL (switch on 3.3)
 * IDE Version: 2.2.1 or 1.8.19
 * IDE board:   Arduino Pro or ProMini  8 MHz  3.3
 * LoRa Declaration on tab  Radio.h
 * Wiring:  see power point 
 * Warning!  RFM95 must be powered with an external supply at 3.3 V. The 3V3 FTDI output is not sufficient

 * Paolo Bonelli  25/02/2025  //  Trasmissione del numero di impulsi grezzi da XIAO_2
 * Paolo Bonelli  24/02/2026  //  In aggiunta alle variabili di prima, trasmette i decimi di mm di pioggia cumulati
 ^                            //  che azzera dopo i 65000
 *                18/05/2026  //  adattato per Cascinet
 */
#include "Radio.h"  // use LoRa.h Library
#include "Packet.h"
#include <Wire.h>
#include <BME280I2C.h>
#include "LowPower.h"
BME280I2C bme;    // Default : forced mode, standby time = 1000 ms
                  // Oversampling = pressure ×1, temperature ×1, humidity ×1, filter off,
#define TARGET_ID_1 0x08   //  Slave address XIAO 1  pluviometer
#define TARGET_ID_2 0x09   //  Slave address XIAO 2  anemometer
#define pinDir  A0
#define pinLEA  A1
int pinXIAO_1 = 5;     // Output pin that is set on HIGH just before Data Request to XIAO_1 (pluviometer)
int pinXIAO_2 = 7;     // Output pin that is set on HIGH just before Data Request to  XIAO_2 (anemometer)
uint16_t ncicli =    0;
uint16_t TotalCount1 =    0;         //  number of counts from XIAO_1 SAMD21 , Interrupt 1
uint16_t TotalCountOld1 = 0;         //  number of previous counts from XIAO_1 SAMD21 , Interrupt 1
uint16_t TotalCount2 =    0;         //  number of counts from XIAO_2 SAMD21 , Interrupt 1
uint16_t TotalCountOld2 = 0;         //  number of previous counts from XIAO_2 SAMD21 , Interrupt 1
uint16_t ntentativi = 0;
uint16_t npulse_1 = 0;
uint16_t npulse_2 = 0;
uint16_t nvett_RF5[5];
uint16_t nvett_RF60[60];
uint16_t RainCum = 0;
uint16_t nvett_WS10[10];

//         
//  Maximum number of loops between two messages. It will be defined at the end of Setup; 

uint16_t ncicliMax = 0;    
byte I2Cflag = 0;

////////////////////////////////////////////////////////////    
byte  ECHO = 0;          // = 1 it's test mode and it prints on serial monitor; 
//                          = 0 it's operative mode with sleep and it doesn't print
////////////////LoRa parameter/////////////////////////////////////////////////////////
// LoRa Frequency, you can't write 868.0E6, you must write 868E6 or 868.1E6, 868.2E6...
//#define RF95_FREQ    868E6     
#define RF95_FREQ    868.2E6     
//#define RF95_POW     23  // Max transmitting power dBm  with RadioHead library
#define RF95_POW     20      // Max Transmitting power dBm  with LoRa.h library
// Spread Factor WARNING: If you change spreading factor 7 to other values, time between two messages will change.
#define SF           7               
///////////////////////////////////////////////////////////////////
void setup() {
  
  pinMode(pinXIAO_1,OUTPUT);
  digitalWrite(pinXIAO_1,LOW);
  pinMode(pinXIAO_2,OUTPUT);
  digitalWrite(pinXIAO_2,LOW);
  
  Wire.begin(); // join i2c bus (address optional for master) 
  if(ECHO){
    Serial.begin(115200);
    delay(100);
     Serial.println(F("ProMini_TX_PluvioAnemos_cascinet_V9.ino")); 
  }
  /*
  ntentativi = 0;
  while(!bme.begin()&& ntentativi < 5){
      ntentativi++;
      if(ECHO)Serial.println("Could not find BME280 sensor!");
      delay(500);
  }
  if(ntentativi < 5)bme.begin();
  if(ECHO)Serial.println("BME280 sensor found!");
  */
  RadioInit();
//
     if(ECHO)Serial.println(F("Request to XIAO_1"));
     digitalWrite(pinXIAO_1,HIGH);
    altDelay(1);
    digitalWrite(pinXIAO_1,LOW);
    Wire.beginTransmission(TARGET_ID_1);
      readXIAO_1();
      npulse_1 = TotalCount1 - TotalCountOld1;
      if(ECHO){
        Serial.print(F("nuovi impulsi "));Serial.println(npulse_1);
      }
      TotalCountOld1 = TotalCount1;
    Wire.endTransmission();
    altDelay(10);
//
    if(ECHO)Serial.println(F("Request to XIAO_2"));
    digitalWrite(pinXIAO_2,HIGH);
    altDelay(1);
    digitalWrite(pinXIAO_2,LOW);
    Wire.beginTransmission(TARGET_ID_2);
      readXIAO_2();
      npulse_2 = TotalCount2 - TotalCountOld2;
      TotalCountOld2 = TotalCount2;
      if(ECHO){
        Serial.print(F("nuovi impulsi "));Serial.println(npulse_2);
      }
    Wire.endTransmission(); 
  Transmit();
//
 if(ECHO){
     Serial.println(F("end of setup"));
 }
 for (byte i= 0; i < 5; i++){
   nvett_RF5[i] = 0;
 }
 for (byte i= 0; i < 60; i++){
   nvett_RF60[i] = 0;
 }
  for (byte i= 0; i < 10; i++){
   nvett_WS10[i] = 0;
 }
 ncicliMax = 12;
 if(ECHO)ncicliMax = 4;
}
/////////////////////////////////////////////////////////////////
void loop() {
  ncicli++;
  if(ECHO){
    Serial.println();
    Serial.print(F("ciclo n."));
    Serial.println(ncicli);
  }

  if(ncicli >= ncicliMax){
// This delay is for setting the right time between two transmission
//  With ncicliMax = 12, SLEEP_4S and altDelay(1200) we can have 60 second
    altDelay(1200);
//  put pin 5 on HIGH in order to advise XIAO that ProMicroLoRa is asking for data
//
    if(ECHO){
    Serial.println();
    Serial.print(F("            Ciclo n. "));Serial.println(npacket);
    }
//    if(ECHO)Serial.println("Request to BME280");
    /*
    readBME280();
    if(ECHO){
      Serial.print("BMEtemp10 ");Serial.println(minni.Data41005.BMEtemp10);
      Serial.print("BMEhum ");Serial.println(minni.Data41005.BMEhum);
      Serial.print("BMEpres10 ");Serial.println(minni.Data41005.BMEpres10);
    }
//*/
    if(ECHO)Serial.println(F("Request to wind vane"));
    readLEA();
    readDirection();
//
//                                             Request to XIAO_1 (pluviometer)
    if(ECHO)Serial.println(F("Request to XIAO_1"));
    digitalWrite(pinXIAO_1,HIGH);
    altDelay(1);
    digitalWrite(pinXIAO_1,LOW);
    I2Cflag = 0;
    Wire.beginTransmission(TARGET_ID_1);
     readXIAO_1();
    Wire.endTransmission();

    if(I2Cflag == 1){  //  No I2C, put all data to 0 and I2Cflag into the 11° byte (WD1)
          for(int i = 0; i < Length; i++){
             minni.bufVar[i] = 0;
          }
          minni.bufVar[12] = I2Cflag;
          minni.bufVar[11] = 0;
         Transmit();

    }else if(I2Cflag == 2){   // Error in data from XIAO1, put 9999 and manage it in rain
         npulse_1 = 9999;
         rain();

    }else if(I2Cflag == 0){   // Good data 
         npulse_1 = TotalCount1 - TotalCountOld1;
         if(ECHO){
               Serial.print(" XIAO1 npulse_1 ");Serial.println(npulse_1);
         }
         TotalCountOld1 = TotalCount1;
         rain();
    }
    altDelay(10);
//
//                Request to XIAO_2
    if(ECHO)Serial.println(F("Request to XIAO_2"));
    digitalWrite(pinXIAO_2,HIGH);
    I2Cflag = 0;
    altDelay(1);
    digitalWrite(pinXIAO_2,LOW);
    Wire.beginTransmission(TARGET_ID_2);
      readXIAO_2();
    Wire.endTransmission(); 
    if(I2Cflag == 3){    //No I2C, put all data to 0 and I2Cflag into the 12° byte (WD1) 
          for(int i = 0; i < Length; i++){
              minni.bufVar[i] = 0;
          }
          minni.bufVar[12] = I2Cflag;
          minni.bufVar[11] = 0;
          Transmit();
    }else if(I2Cflag == 4){   // Error in data from XIAO2, put 9999 and manage it in wind()
         npulse_2 = 9999;
         wind();
    }else if(I2Cflag == 0){   //  Quite good data
 
          // Check validity of npulse_2: if the minimum average wind detectable is 0.5 m/s in 1 min, npulse will be
          // 30 (30 turn in one minute is 30 m / 60 s = 0.5 m/s)
          npulse_2 = TotalCount2 - TotalCountOld2;
          if(ECHO){
               Serial.print(F("XIAO2 npulse_2 "));Serial.println(npulse_2);
          }
         if(nvett_WS10[9] == 0 && npulse_2 > 100){  //  100 means 100 m in 1 minute = 1.7 m/s
              npulse_2 = 0;
         }
         TotalCountOld2 = TotalCount2;
         if(ECHO){
            Serial.print(F("XIAO2 npulse_2 correct "));Serial.print(npulse_2);
            Serial.print(F("TotalCount2 "));Serial.println(TotalCount2);          
         }
         wind();
    }
    Transmit();
    ncicli = 0;
   }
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
    LoRa.sleep();
    LowPower.powerDown(SLEEP_4S, ADC_OFF, BOD_OFF);
 }
}
