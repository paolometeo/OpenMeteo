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
//  41002;          byte 8 + 14; 

uint16_t ID_TX = 41003;
uint16_t Length = 22;  
//  WARNING: Always put floats first, then integers, then byte variables, otherwise it will decode badly.
typedef struct packet41003{
int16_t        BMEtemp10;  // Temperature from BME280  in tenths of 1 degree Celsius (int16_t is for negative integer)
uint16_t       BMEhum;     // Humdity from BME280      in % (integer)
uint16_t       BMEpres10;  // Local atmospheric pressure from BME280  in tenths of 1 hPa
int16_t        DStemp;     // Temperature from DS18B20  in tenths of 1 degree Celsius (int16_t is for negative integer)
uint16_t       Rad;        // Solar radiation in tenths of Watt/m2
uint16_t       Fan;       //  Fan status
uint16_t       Flet;      //  Fletcher parameter for quality control 
};
//  these declarations must not be changed
 typedef union pluto {
  packet41003 Data41003;            //  Dataxxxxx is the name of the structure to be joined to bufVar
  byte bufVar[MXVAR];               //  array of bytes to be joined with the structure
};
pluto minni;                       //  minni is the name of the union type pluto
