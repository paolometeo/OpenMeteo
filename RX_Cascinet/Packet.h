uint16_t ID1 = 41003;  // Centralina meteo BME280 e Radiometro (Cascinet)
uint16_t ID2 = 41005;  // Centralina meteo Pluvio e anemometro (Cascinet)
uint16_t ID3 = 30001;  // SoilMoisture (Cascinet)

//  41003; byte 8 + 14
//  ATTENZIONE mettere sempre prima i float, poi gli interi, poi le variabili byte, altrimenti decodifica male
struct packet41003{
int16_t        BMEtemp10_2;  // Temperature from BME280  in tenths of 1 degree Celsius (int16_t is for negative integer)
uint16_t       BMEhum_2;     // Humdity from BME280      in % (integer)
uint16_t       BMEpres10_2;  // Local atmospheric pressure from BME280  in tenths of 1 hPa
int16_t        DStemp;     // Temperature from DS18B20  in tenths of 1 degree Celsius (int16_t is for negative integer)
uint16_t       Rad;        // Solar radiation in tenths of Watt/m2
uint16_t       Fan;       //   Fan status
uint16_t       Flet_2;      // Fletcher parameter for check 
};

AdafruitIO_Feed *Temperature_2 =   io.feed("Temperature_2");
AdafruitIO_Feed *Humidity_2 =      io.feed("Humidity_2");
AdafruitIO_Feed *Pressure_2 =      io.feed("Pressure_2");
AdafruitIO_Feed *Dallas =          io.feed("Dallas");
AdafruitIO_Feed *RadDavis      =   io.feed("RadDavis");
AdafruitIO_Feed *Fan           =   io.feed("Fan");
AdafruitIO_Feed *Fletcher_2 =      io.feed("Fletcher_2");
AdafruitIO_Feed *Battery =         io.feed("Battery");

//  41005;          byte 8 + 16; 
//  ATTENZIONE mettere sempre prima i float, poi gli interi, poi le variabili byte, altrimenti decodifica male
typedef struct packet41005{
uint16_t       WS1;        // Average Wind speed in the last 1 minute   (m/s)
uint16_t       WS10;       // Average Wind speed in the last 10 minutes (m/s)
uint16_t       WD1;        // Istantaneous wind direction every 1 minute (degree)
uint16_t       RF5;        // Rainfall amount in 5 minutes in tenths of 1 mm
uint16_t       RF60;       // Rainfall amount in 60 minutes in tenths of 1 mm
uint16_t       RFcum;      // Rainfall cumulated in tenths of 1 mm
uint16_t       LEA;      // Leaf Wetness (0 - 1023)
uint16_t       Flet;       // Fletcher parameter for check 
};
AdafruitIO_Feed *WindSpeed_1  =io.feed("WindSpeed_1");
AdafruitIO_Feed *WindSpeed_10 =io.feed("WindSpeed_10");
AdafruitIO_Feed *WindDir      =io.feed("WindDir");
AdafruitIO_Feed *Rain_5       =io.feed("Rain_5");
AdafruitIO_Feed *Rain_60      =io.feed("Rain_60");
AdafruitIO_Feed *Rain_cum     =io.feed("Rain_cum");
AdafruitIO_Feed *LeafWet     =io.feed("LeafWet");
AdafruitIO_Feed *Flet5        =io.feed("Flet5");

typedef struct packet30001{
int16_t       RoughSM_1;  
int16_t       PercW_1;  
};
AdafruitIO_Feed *SoilMoisture_1  =io.feed("SoilMoisture_1");
AdafruitIO_Feed *SoilMoiPerc_1 =io.feed("SoilMoiPerc_1");
AdafruitIO_Feed *SMbattery_1 =io.feed("SMbattery_1");

union pluto {
  packet41003 Data41003; 
  packet41005 Data41005; 
  packet30001 Data30001;
   byte bufVar[MXVAR];               
};
pluto minni;                       //  minni is the name of the union type pluto
