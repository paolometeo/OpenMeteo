// I2C setting
#include <Wire.h>

// BME280 settings
#include <BME280I2C.h>
BME280I2C bme;    // Default : forced mode, standby time = 1000 ms
                  // Oversampling = pressure ×1, temperature ×1, humidity ×1, filter off,

//  Onewire settings
#include <OneWire.h>
#include <DallasTemperature.h>
#define  TEMPERATURE_PRECISION 12
const uint8_t   ONE_WIRE_BUS = 3;
OneWire  oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
uint16_t numberOfDevices; // Number of temperature devices found
DeviceAddress tempDeviceAddress; // We'll use this variable to store a found device address

//   ADS1115 settings
#include <Adafruit_ADS1X15.h>
Adafruit_ADS1115 ads1115_0;  
byte I2Cpresent = 0;
byte error = 0;