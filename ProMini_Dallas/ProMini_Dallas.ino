//  ProMini_Dallas
//
//  This programm works with this hardware:
//  arduino ProMini 8 MHz e 3V3
//  One or more DS18B20 temperature sensors
//  USB Programming cable:   USB mini + FT232RL FTDI USB 3.3V TTL (switch on 3.3)
//  IDE Version: 2.3.3 or higher
//  IDE Setting:
//  On Arduino IDE, select:
//  board: "Arduino Pro or Pro Mini"
//  Processor:  "ATmega328P (3V3, 8MHz)"
//  Port:  That one the system wants
//  Warning:  before uploading this program close all the Serial Monitor windows
//
//  Paolo Bonelli 30/09/2026
/////////////////////////////////////////////////////////////////
#include <OneWire.h>       // One Wire protocol library
#include <DallasTemperature.h>   //  DS18B20 library
// Data wire is plugged TO GPIO 4 of ProMini
#define ONE_WIRE_BUS 5
OneWire oneWire(ONE_WIRE_BUS);

// Setup a oneWire instance to communicate with any OneWire devices (not just Maxim/Dallas temperature ICs)
// Pass our oneWire reference to Dallas Temperature library. 
DallasTemperature sensors(&oneWire);

// Number of temperature devices found
int numberOfDevices = 0;

// We'll use this variable to store a found device address
DeviceAddress tempDeviceAddress; 

//
float TimePassed = 0;
float TimeOld = 0;
// temp[0]: temp[1]:  Declaration for maximum two DS18B20 sensors, but you can increase 
// that number as you like
float temp[2];  
//
void setup() {
  Serial.begin(115200);
// Start up the library Dallas and find the number of temperature sensors
  sensors.begin();
  int g = 0;
  while(numberOfDevices == 0){
  // Grab a count of devices on the wire
    numberOfDevices = sensors.getDeviceCount();
    Serial.print("Locating devices...");
    Serial.print("Found ");
    Serial.print(numberOfDevices, DEC);
    Serial.println(" devices.");
    g++;
  // After 10 attempts, if it hasn't found anything, it exits the while loop. 
    if(g > 10)break;  
  }
  // locate devices on the bus
  Serial.print("Locating devices...");
  Serial.print("Found ");
  Serial.print(numberOfDevices, DEC);
  Serial.println(" devices.");
  
  // Loop through each device and print out address
  for(int i=0;i<numberOfDevices; i++){
    // Search the wire for address
    if(sensors.getAddress(tempDeviceAddress, i)){
      Serial.print("Found device ");
      Serial.print(i, DEC);
      Serial.print(" with address: ");
      printAddress(tempDeviceAddress);
      Serial.println();
    } else {
      Serial.print("Found ghost device at ");
      Serial.print(i, DEC);
      Serial.print(" but could not detect address. Check power and cabling");
    }
  }
}

//////////////////////////////////////////////// 
void loop() {
      
// Request to read temperatures
      sensors.requestTemperatures(); // Send the command to get temperatures
  // Loop through each device, print out temperature data
  for(int i = 0; i < numberOfDevices; i++){
    // Search the wire for address
    if(sensors.getAddress(tempDeviceAddress, i)){
      // Output the device ID
      Serial.print("Temperature for device: ");
      Serial.println(i,DEC);
      // Print the data
      temp[i] = sensors.getTempC(tempDeviceAddress);
      Serial.print("Temp C: ");
      Serial.print(temp[i]);
      Serial.println();
    }
  }
}