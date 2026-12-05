#include <stdint.h>
/*
The stdint.h header file…included automatically by the Arduino compiler…declares 
a set of known-sized integer types which can be relied on.
int8_t is always, by definition an 8-bit signed value (−128 to +127), 
uint8_t is 8 bits unsigned (0 to 255). One byte in RAM.
int16_t is always, by definition an 16-bit signed value (−32,768 to +32,767), 
uint16_t is 16 bits unsigned (0 to 65,535). Two bytes in RAM.
int32_t is always, by definition a 32-bit signed value (−2,147,483,648 to +2,147,483,647), 
uint32_t is 32 bits unsigned (0 to 4,294,967,295). Four bytes in RAM.
https://learn.adafruit.com/deciphering-strange-arduino-code/stdint
*/
//  41005;          byte 8 + 14; 

uint16_t ID_TX = 41005;
uint16_t Length = 24;  
//  ATTENZIONE mettere sempre prima i float, poi gli interi, poi le variabili byte, altrimenti decodifica male
typedef struct packet41005{
uint16_t       WS1;        // Average Wind speed in the last 1 minute   (m/s)
uint16_t       WS10;       // Average Wind speed in the last 10 minutes (m/s)
uint16_t       WD1;        // Istantaneous wind direction every 1 minute (degree)
uint16_t       RF5;        // Rainfall amount in 5 minutes in tenths of 1 mm
uint16_t       RF60;       // Rainfall amount in 60 minutes in tenths of 1 mm
uint16_t       RFcum;      // Rainfall cumulated in tenths of 1 mm
uint16_t       LEA;        // Leaf wetness  (0 - 1023)
uint16_t       Flet;       // Fletcher parameter for check 
};
//  these declarations must not be changed
 typedef union pluto {
  packet41005 Data41005;            //  Dataxxxxx is the name of the structure to be joined to bufVar
  byte bufVar[MXVAR];               //  array of bytes to be joined with the structure
};
pluto minni;                       //  minni is the name of the union type pluto
