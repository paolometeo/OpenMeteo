/*
 * Prova_piranometerDFRobot 
 *
 * This program test the sensor DFrobot Photoelectric Solar Radiation
 * Hardware:
 *   Arduino Pro Mini 3V3 8 MHz
 *   DFrobot  RS485 Photoelectric Solar Radiation Sensor 
 *   DFrobot  Active Isolated RS485 to UART Signal Adapter Module
 *   Wiring:
 *   Power Supply    Pro Mini     RS485 Adapter   Sensor
 *   +5V              RAW           +           
 *   GND              GND           -
 *                     6            R (blue)
 *                     5            T (green)
 *                                  12V           brown
 *                                  GND           black
 *                                  A             yellow
 *                                  B             blue  
 * USB Programming cable:   USB mini + FT232RL FTDI USB 3.3V TTL (switch on 3.3)
 * IDE Version: 2.3.3 or 1.8.19
 * IDE board:   Arduino Pro or ProMini  8 MHz  3.3
//  Warning:  before uploading this program close all the Serial Monitor windows
 *
 *    Paolo Bonelli 19/11/2026
*/
#include <SoftwareSerial.h>
#define rx 6  //  blue
#define tx 5  //  green
SoftwareSerial mySerial(rx,tx);
// byte array needed to start data transmission
uint8_t Com[8] = { 0x01, 0x03, 0x00, 0x00, 0x00, 0x01, 0x84, 0x0A };  
int TSR;
void setup() {
  Serial.begin(9600);
  Serial.println("Prova_piranometerDFRobot ");
  //  baud rate suggested by DFrobot
  mySerial.begin(4800); 
}
void loop() {
  readTSR();             // read incoming data from sensor
  Serial.print("TSR = ");
  Serial.print(TSR);     //  Solar radiation in W/m2
  Serial.println(" W/m² ");
  delay(1000);
}





