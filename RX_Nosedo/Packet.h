//  Identification 
uint16_t ID1 = 31001;  // Geiger  
uint16_t ID4 = 41002;  // Centralina meteo DAVIS (OffCampus)  
uint16_t ID6 = 41004;  // Impianto DROPS (OffCampus)  
uint16_t ID8 = 41006;  // Message transmitted 8+4 for Autorest

//  41002;          byte 8 + 22; 
//  WARNING: Always put floats first, then integers, then byte variables, otherwise it will decode badly.
struct packet41002{
int16_t        BMEtemp10;  // Temperature from BME280  in tenths of 1 degree Celsius
uint16_t       BMEhum;     // Humdity from BME280      in % (integer)
uint16_t       BMEpres10;  // Local atmospheric pressure from BME280  in tenths of 1 hPa
uint16_t       WS1;        // Average Wind speed in the last 1 minute   (m/s)
uint16_t       Pulse2;     // Number of new pulses from XIAO2 (Wind)
uint16_t       WS10;       // Average Wind speed in the last 10 minutes (m/s)
uint16_t       WD1;        // Istantaneous wind direction every 1 minute (degree)
uint16_t       RF5;        // Rainfall amount in 5 minutes in tenths of 1 mm
uint16_t       RF60;       // Rainfall amount in 60 minutes in tenths of 1 mm
uint16_t       RFcum;      // Rainfall cumulated in tenths of 1 mm
uint16_t       Flet41002;       // Fletcher parameter for check 
};

AdafruitIO_Feed *Temperature =   io.feed("Temperature");
AdafruitIO_Feed *Humidity =      io.feed("Humidity");
AdafruitIO_Feed *Pressure =      io.feed("Pressure");
AdafruitIO_Feed *WindSpeed_1 =   io.feed("WindSpeed_1");
AdafruitIO_Feed *Pulse2      =   io.feed("Pulse2");
AdafruitIO_Feed *WindSpeed_10 =  io.feed("WindSpeed_10");
AdafruitIO_Feed *WindDir =       io.feed("WindDir");
AdafruitIO_Feed *Rain_5 =        io.feed("Rain_5");
AdafruitIO_Feed *Rain_60 =       io.feed("Rain_60");
AdafruitIO_Feed *RainCum =       io.feed("RainCum");
AdafruitIO_Feed *Fletcher41002 =      io.feed("Fletcher41002");
AdafruitIO_Feed *Battery2 =       io.feed("Battery2");

//  41004;          byte 8 + 28; 

struct packet41004{    // 41004 
//    valv        status    flagValvola
//       2        close     1
//       2        open      2

float flu1;       //   L/minuto
float flu2;       //   L/minuto
float vBatt;      //   V         
float vol1;       //  L
float vol2;       //  L
float Profond;    //  m  
uint16_t flagValvola1;  //  
uint16_t flagValvola2;  //  
uint16_t FletDrop;    //  parametro checksum
};

AdafruitIO_Feed *Flusso1    =   io.feed("Flusso1");
AdafruitIO_Feed *Flusso2    =   io.feed("Flusso2");
AdafruitIO_Feed *VoltageBat =   io.feed("VoltageBat");
AdafruitIO_Feed *Volume1    =   io.feed("Volume1");
AdafruitIO_Feed *Volume2    =   io.feed("Volume2 ");
AdafruitIO_Feed *Prof       =   io.feed("Prof");
AdafruitIO_Feed *Valvola1    =   io.feed("Valvola1");
AdafruitIO_Feed *Valvola2    =   io.feed("Valvola2");
AdafruitIO_Feed *FletIdro   =   io.feed("FletIdro");

struct packet41006{
uint16_t        ResetOccurred;  // 
uint16_t        Flet41006;       // Fletcher parameter for check };
};
AdafruitIO_Feed *ResetOc    = io.feed("ResetOc");
AdafruitIO_Feed *n41006     = io.feed("n41006");
AdafruitIO_Feed *FletReset  = io.feed("FletReset");
//
union pluto {
  packet41002 Data41002; 
  packet41004 Data41004;    
  packet41006 Data41006;   
//  packet31001 Data31001;     
   byte bufVar[MXVAR];               
};
pluto minni;                       //  minni is the name of the union type pluto
