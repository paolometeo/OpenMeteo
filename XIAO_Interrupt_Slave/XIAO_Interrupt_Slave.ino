/*
Program XIAO_Interrupt_Slave with XIAO SAMD21  as Slave
The board here use 1 Interrupt pin on D1. The D1 has a pullup 20K resistor connected to 3V3 and
it works as falling pulse counter. The D2 changes its status from LOW to HIGH when the pin 5 
of Arduino Pro Mini (Master) changes too, just before the data request via I2C.
A check sum control has been programmed into the transmission packet between the two board

IDE Board:  Seeeduino XIAO
Cable:      USB-C

Double click on the reset button before setting the com port
upload sketch
click on the reset to run

if you put some Serial.print remember to comment the sleep function

Paolo Bonelli  24/09/2024
Paolo Bonelli  09/01/2025
Paolo Bonelli  30/10/2026

 */
#include <Wire.h>
#define I2C_SLAVE_ADDRESS 0x8 // Address of the slave   XIAO_1 
const int  PIN1 = 1;  // Interrupt pin D1 
const int  PIN2 = 2;  // Interrupt pin D2
////////////////////////////////////////////
byte ECHO = 0;
//////////////////////////////////////////
#include "ArduinoLowPower.h"
volatile uint16_t n1 = 0;  // pulse counter
volatile byte change = 0;  // Interrupt variable from ProMini used to begin transmission from XIAO

void setup()
{
  // Function called when ProMini opens connection on I2C
  Wire.onRequest(onRequest);
  Wire.begin(I2C_SLAVE_ADDRESS);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(PIN1, INPUT);
  pinMode(PIN2, INPUT);
  // Attach a wakeup interrupt on PIN1, calling count1 when the device is woken up
  // Attach a wakeup interrupt on PIN2, calling status when the device is woken up
  LowPower.attachInterruptWakeup(PIN1, count1, FALLING);
  LowPower.attachInterruptWakeup(PIN2, status, CHANGE);
  Serial.begin(9600);
  delay(2000);
  if(ECHO)  Serial.println("  Setup Finito ");
}

void loop()
{
  if(change){
// a request from Master is coming, give it the time to transmit data
     altDelay(2000);
     change = 0;
  }
if(!ECHO)LowPower.sleep();
}
