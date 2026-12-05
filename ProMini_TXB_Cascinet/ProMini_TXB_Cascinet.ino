/*
* ProMini_TXB_Cascinet.ino  
*   
*It transmits temperature, humidity and pressure from BME280. This is a sensor inside the solar shield.
*It transmits temperature of the higher disk of the solar shield measured by DS18B20 
*It transmits  solar irradiation from Davis 6450 pyranometer, via ADS1115 ADC amplifier
*It switches on and off the fan of the solar shield (optional)
*
*  Computed and transmited variables are in packet.h
 * Hardware: ProMiniLoRa board (Arduino Pro Mini with  LoRa module RFM95); 
 * USB Programming cable:   USB mini + FT232RL FTDI USB 3.3V TTL (switch on 3.3)
 * IDE Version: 2.3.3 or 1.8.19
 * IDE board:   Arduino Pro or ProMini  8 MHz  3.3
 * LoRa Declaration on tab  Radio.h
 * Wiring:  see the book 
 * Warning!  ProMiniLoRa must be powered by an external supply at 5 V on RAW pin. 
 *   Because the 3V3 FTDI output is not sufficient for LoRa Tranceiver

 * Paolo Bonelli  09/03/2025  //  
 */
#include "Radio.h"     //  library and byte array declaration, pin declarations
#include "Packet.h"    //  message structure declaration
#include "Sens.h"      //  sensor declarations
#include "LowPower.h"  //  Sleep library
#define   pinRad  0    // ADS1115 analog pin connected with the DAVIS Radiometer
#define   pinFan  5    // Digital pin controlling the Fan (optional)
uint16_t ncicli =    0;
float FanTime   = 60000.0;
float Soglia    = 3000;  // (0.1 mW/m2) if Radiation value is more than Soglia, 
//                          fan will be switched on for FanTime ms
int FanSpeed    = 200;  //  number between 0 and 255 that controls the fan speed
//         
//  Maximum number of loops between two messages. It will be defined at the end of Setup; 
uint16_t ncicliMax = 0;    
uint8_t    I2Cflag = 0;
////////////////////////////////////////////////////////////    
byte  ECHO = 0;          // = 1 it's test mode and it prints on serial monitor; 
//                          = 0 it's operative mode with sleep and it doesn't print
////////////////LoRa parameter/////////////////////////////////////////////////////////
// LoRa Frequency, you can't write 868.0E6, you must write 868E6 or 868.1E6, 868.2E6...
#define RF95_FREQ    868.2E6     
//#define RF95_POW   23   // Max transmitting power dBm  with RadioHead library
#define RF95_POW     20   // Max Transmitting power dBm  with LoRa.h library
// Spread Factor WARNING: If you change spreading factor 7 to other values, 
// time between two messages will change.
#define SF           7               
///////////////////////////////////////////////////////////////////
void setup() {
   pinMode(pinFan,OUTPUT);
   digitalWrite(pinFan,LOW);
   if(ECHO){
    Serial.begin(9600);
    delay(1000);
    Serial.println("ProMini_TXB_Cascinet.ino"); 
  }
    SensInit();   // Initialize sensors
  //
    ReadBME280();  // Read BME280
    ReadRAD();     // Read Davis pyranometer
    ReadDS();      // Read Dallas DS18B20
//
    if(ECHO)Serial.println(F("               Init Radio "));
    RadioInit();   // Initialize tranceiver
//
    Transmit();    //  Transmit message
    if(ECHO)Serial.println("end of setup");
    ncicliMax = 30;  // It correlate with a periodicity of about 2'40"  (Fan switched off)
    if(ECHO)ncicliMax = 4;  // Just for test
}
/////////////////////////////////////////////////////////////////
void loop() {
  ncicli++;
  if(ncicli >= ncicliMax){
//
     ReadRAD();
     ReadDS();
     ReadBME280();
    if(ECHO){
      Serial.print("BMEtemp10 ");Serial.println(minni.Data41003.BMEtemp10);
      Serial.print("DStemp ");Serial.println(minni.Data41003.DStemp);
      Serial.print("BMEhum ");Serial.println(minni.Data41003.BMEhum);
      Serial.print("BMEpres10 ");Serial.println(minni.Data41003.BMEpres10);
     }

   //  It decides whether to turn on the fan
     minni.Data41003.Fan = 0;
     float diff = minni.Data41003.BMEtemp10 - minni.Data41003.DStemp;
     if(diff < 0)diff = -diff;
     if(diff > 50 && minni.Data41003.Rad > Soglia){
        analogWrite(pinFan, FanSpeed);
        minni.Data41003.Fan = FanSpeed;
        altDelay(FanTime);
        analogWrite(pinFan, 0);
     }
     ReadDS();
     ReadBME280();
     if(ECHO){
      Serial.print("BMEtemp10 ");Serial.println(minni.Data41003.BMEtemp10);
      Serial.print("DStemp ");   Serial.println(minni.Data41003.DStemp);
      Serial.print("BMEhum ");   Serial.println(minni.Data41003.BMEhum);
      Serial.print("BMEpres10 ");Serial.println(minni.Data41003.BMEpres10);
     }
     Transmit();
     ncicli = 0;
  }
  // During test, with ECHO = 1, it doesn't use the sleep but the same delay time (4 s) 
 if(ECHO){
  altDelay(4000);
 }else{
//  The radio and CPU goes to sleep
//  The ProMicro goes to sleep for x second. 
/*
 Possible sleeping time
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
////////////////////// function to print a device address//////////////////////////////////
void printAddress(DeviceAddress deviceAddress){
  for (uint8_t i = 0; i < 8; i++){
    if (deviceAddress[i] < 16) Serial.print("0");
    Serial.print(deviceAddress[i], HEX);
  }
}
