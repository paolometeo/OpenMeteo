//  ProMini_BME280
//
//  This programm works with this hardware:
//  Arduino ProMini 8 MHz e 3V3
//  BME280 sensor: temperature, humidity, pressure
//  USB Programming cable:   USB mini + FT232RL FTDI USB 3.3V TTL (switch on 3.3)
//  IDE Version: 2.3.3 or higher
//  IDE Setting:
//  On Arduino IDE, select:
//  board: "Arduino Pro or Pro Mini"
//  Processor:  "ATmega328P (3V3, 8MHz)"
//  Port:  That one the system wants
//  Warning:  before uploading this program close all the Serial Monitor windows
//
//  Paolo Bonelli 30/09/2026
/////////////////////////////////////////////////////////////////
// I2C setting
#include <Wire.h>   // I2C Library
// BME280 settings
#include <BME280I2C.h>  // BME280 Library
BME280I2C bme;    // Default : forced mode, standby time = 1000 ms
                  // Oversampling = pressure ×1, temperature ×1, humidity ×1, filter off,
byte I2Cpresent = 0;
float Temp(NAN), Hum(NAN), Pres(NAN);
//
void setup() {
    Serial.begin(9600);
    delay(1000);
    Serial.println("ProMini_BME280"); 

//  Init I2C protocol and test it
  uint16_t ntentativi = 0;
  Wire.begin();
  Serial.println(F("               Init I2C "));

//  Test I2C line and address
  Wire.beginTransmission(0x76);
  byte error = Wire.endTransmission();
  if(error == 0){
      I2Cpresent = 1;
  }else{
      I2Cpresent = 0;
  }
  Serial.print(" I2C is present ? ");
  if(I2Cpresent)Serial.print(" YES ");
  if(!I2Cpresent){
        Serial.print(" NO; error = "); Serial.print(error);
  }
  Serial.println();

  //  init BME280
  Serial.println(F("               Init BME280 "));
  ntentativi = 0;
  // Try connecting to BME 5 times 
  while(!bme.begin()&& ntentativi < 5){
      ntentativi++;
      delay(500);
  }
  if(ntentativi < 5){
    bme.begin();
    Serial.println("BME280 sensor found!");
  }else{
    Serial.println("Could not find BME280 sensor!");
  }
}
/////////////////////////////////////////////////////////////////
void loop() {
    Temp = bme.temp();
    Hum = bme.hum();
    Pres = bme.pres();
    Serial.println(F("Original value from BME280 "));
    Serial.print(F("temp: "));Serial.print(Temp);Serial.println(F(" °C"));
    Serial.print(F(" hum: "));Serial.print(Hum); Serial.println(F(" %"));
    Serial.print(F(" pres "));Serial.print(Pres);Serial.println(F(" hPa"));
    delay(1000);
}