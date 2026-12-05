/* PM25_test_UART_sleep 
*  Test sketch for Adafruit PMS5003 sensor with UART and sleep
 * USB Programming cable:   USB mini + FT232RL FTDI USB 3.3V TTL (switch on 3.3)
 * IDE Version: 2.3.3 or 1.8.19
 * IDE board:   Arduino Pro or ProMini  8 MHz  3.3
 * Wiring:  see the book 
 * Warning!  ProMini with this sensor must be powered by an external supply at 5 V on RAW pin. 
*/

#include "Adafruit_PM25AQI.h"

// If your PM2.5 is UART only, for UNO and others (without hardware serial) 
// we must use software serial...
#include "LowPower.h"       // Sleep library
#include <SoftwareSerial.h> // UART Library for any digital pin
#define rx 5
#define tx 6                // This hardware connection can be omitted
#define LED 3               // LED connection
#define SET 7               // Stend-by connection

SoftwareSerial pmSerial(rx, tx);
Adafruit_PM25AQI aqi = Adafruit_PM25AQI();
/*
// ECHO = 1: Some output was printed; 
byte ECHO1 = 0;  // Concentration Units (standard)
byte ECHO2 = 0;  // Concentration Units (environmental)
byte ECHO3 = 0;  // Particles > some size
byte ECHO4 = 0;  // AQI  Air Quality Index
*/
uint16_t ncicli = 0;
uint16_t ncicliMax = 5;  // max number of loop before collecting PM data
void setup() {

  // Wait for serial monitor to open
  /*
  Serial.begin(115200);
  Serial.println("PM25_test_UART_sleep");
  while (!Serial) delay(10);
  Serial.println("PM25_test_UART_sleep");
*/
  // Wait three seconds for sensor to boot up!
  delay(3000);
  pinMode(LED,OUTPUT);
  digitalWrite(LED,LOW);
  pinMode(SET,OUTPUT);
  digitalWrite(SET,LOW); // switch off the sensor


  // If using serial, initialize it and set baudrate before starting!
  pmSerial.begin(9600);
  int flag = aqi.begin_UART(&pmSerial);
  if (! flag) { // connect to the sensor over software serial 
//    Serial.println("Could not find PM 2.5 sensor!");
    while (1) delay(10);
  }
//  Serial.println("PM25 found!");
}
///////////////////////////////////////////////////
void loop() {
  ncicli++;
  if(ncicli >= ncicliMax){
    digitalWrite(SET,HIGH);  // switch on the sensor
    delay(3000);
    pmSerial.begin(9600);    // Initialize the sensor
    PM25_AQI_Data data;
    if (! aqi.read(&data)) {
 //   Serial.println("Could not read from AQI");
    
    delay(500);  // try again in a bit!
    return;
    }
  /*
  if(ECHO1){
  Serial.println("AQI reading success");

  Serial.println(F("---------------------------------------"));
  Serial.println(F("Concentration Units (standard)"));
  Serial.print(F("PM 1.0: ")); Serial.print(data.pm10_standard);Serial.println(" ug/m3");
  Serial.print(F("PM 2.5: ")); Serial.print(data.pm25_standard);Serial.println(" ug/m3");
  Serial.print(F("PM 10: ")); Serial.print(data.pm100_standard);Serial.println(" ug/m3");
  }
  if(ECHO2){
  Serial.println(F("---------------------------------------"));
  Serial.println(F("Concentration Units (environmental)"));
  Serial.print(F("PM 1.0: ")); Serial.print(data.pm10_env);Serial.println(" ug/m3");
  Serial.print(F("PM 2.5: ")); Serial.print(data.pm25_env);Serial.println(" ug/m3");
  Serial.print(F("PM 10: ")); Serial.print(data.pm100_env);Serial.println(" ug/m3");
  }
  if(ECHO3){
  Serial.println(F("---------------------------------------"));
  Serial.print(F("Particles > 0.3um / 0.1L air:")); Serial.println(data.particles_03um);
  Serial.print(F("Particles > 0.5um / 0.1L air:")); Serial.println(data.particles_05um);
  Serial.print(F("Particles > 1.0um / 0.1L air:")); Serial.println(data.particles_10um);
  Serial.print(F("Particles > 2.5um / 0.1L air:")); Serial.println(data.particles_25um);
  Serial.print(F("Particles > 5.0um / 0.1L air:")); Serial.println(data.particles_50um);
  Serial.print(F("Particles > 10 um / 0.1L air:")); Serial.println(data.particles_100um);
  }
  if(ECHO4){
  Serial.println(F("---------------------------------------"));
  Serial.println(F("AQI"));
  Serial.print(F("PM2.5 AQI US: ")); Serial.println(data.aqi_pm25_us);
  Serial.print(F("PM10  AQI US: ")); Serial.println(data.aqi_pm100_us);
//  Serial.print(F("PM2.5 AQI China: ")); Serial.print(data.aqi_pm25_china);
//  Serial.print(F("\tPM10  AQI China: ")); Serial.println(data.aqi_pm100_china);
  }
  */
  float pippo_1 = data.pm10_standard;    // less then 1 micron  concentration
  float pippo_25 = data.pm25_standard;   // less then 2.5 micron  concentration
  float pippo_10 = data.pm100_standard;  // less then 10 micron  concentration

//  Blink the LED
  for(int i = 0;i < 5; i++){
    digitalWrite(LED,HIGH);
    delay(300);
    digitalWrite(LED,LOW);
    delay(300);
  }
  pmSerial.end();   // Finish the UART connection
  pinMode(tx, OUTPUT);
  digitalWrite(tx, LOW); // Avoid phantom powering to the module
  pinMode(rx, INPUT);    // 
  ncicli = 0;
    digitalWrite(SET,LOW);  // switch off the sensor
  }
 // Serial.println(F("---------------------------------------"));
 // Serial.println();
  LowPower.powerDown(SLEEP_4S, ADC_OFF, BOD_OFF);
//  delay(5000);
}