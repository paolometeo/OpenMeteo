//  Prova_Rad_Davis
//
//  This programm works with this hardware:
//  Arduino ProMini 8 MHz e 3V3
//  Davis Solar Radiometer 
//  ADS1115  16 bit ADC
//  USB Programming cable:   USB mini + FT232RL FTDI USB 3.3V TTL (switch on 3.3)
//  IDE Version: 2.3.3 or higher
//  IDE Setting:
//  On Arduino IDE, select:
//  board:      "Arduino Pro or Pro Mini"
//  Processor:  "ATmega328P (3V3, 8MHz)"
//  Port:       That one the system wants
//  Warning:  before uploading this program close all the Serial Monitor windows
//
//  Paolo Bonelli 24/10/2026

#include <Wire.h>  // I2C library
#include <Adafruit_ADS1X15.h>  //   ADS1115 library
Adafruit_ADS1115 ads1115_0;    //   Object for input A0
byte I2Cpresent = 0;
byte error = 0;
#define   pinRad  0  // ADS1115 analog pin connected with the DAVIS Radiometer
//
void setup() {
  // put your setup code here, to run once:
    Serial.begin(9600);
    delay(500);
    Serial.println("Prova_Rad_Davis.ino"); 
    SensInit();  // Init I2C and ADS1115; see function SensInit.ino
}

void loop() {
  // put your main code here, to run repeatedly:
     ReadRAD();  // See function ReadRad.ino
     delay(1000);
}
