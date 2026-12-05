/* PM25_test_UART
Test sketch for PMS5003 sensor with UART

 * USB Programming cable:   USB mini + FT232RL FTDI USB 3.3V TTL (switch on 3.3)
 * IDE Version: 2.3.3 or 1.8.19
 * IDE board:   Arduino Pro or ProMini  8 MHz  3.3
 * Wiring:  see the book 
 * Warning!  ProMini with this sensor must be powered by an external supply at 5 V on RAW pin. 
 */
#include "Adafruit_PM25AQI.h"
#include <SoftwareSerial.h>
#define rx 5
#define tx 6
#define SET 7
SoftwareSerial pmSerial(rx, tx);
Adafruit_PM25AQI aqi = Adafruit_PM25AQI();
////////////////////////
byte ECHO1 = 1;  // Concentration Units (standard)
byte ECHO2 = 0;  // Concentration Units (environmental)
byte ECHO3 = 1;  // Particles > tot
byte ECHO4 = 1;  // AQI
/////////////////////////
void setup() {
  pinMode(SET,OUTPUT);
  digitalWrite(SET,HIGH);
  Serial.begin(115200);
  Serial.println("PM25_test_UART");
  while (!Serial) delay(10);
  Serial.println("PM25_test_UART");
  // Wait three seconds for sensor to boot up!
  delay(3000);

  // If using serial, initialize it and set baudrate before starting!
  // Uncomment one of the following
  //Serial1.begin(9600);
  pmSerial.begin(9600);

  // There are 3 options for connectivity!
 // if (! aqi.begin_I2C()) {           // connect to the sensor over I2C
  //if (! aqi.begin_UART(&Serial1)) { //  connect to the sensor over hardware serial
  if (! aqi.begin_UART(&pmSerial)) { // connect to the sensor over software serial 
    Serial.println("Could not find PM 2.5 sensor!");
    while (1) delay(10);
  }
  Serial.println("PM25 found!");
}
///////////////////////////////////////////////////
void loop() {
  digitalWrite(SET,HIGH);  // switch on sensor
  PM25_AQI_Data data;
  if (! aqi.read(&data)) {
    Serial.println("Could not read from AQI");
    delay(500);  // try again in a bit!
    return;
  }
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
  Serial.println(F("---------------------------------------"));
  Serial.println();
//  digitalWrite(SET,LOW);  // Switch off sensor
  delay(5000);
}