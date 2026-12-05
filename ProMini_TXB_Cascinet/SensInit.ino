void SensInit(){

// test I2C bus
  uint16_t ntentativi = 0;
  Wire.begin();
  if(ECHO)Serial.println(F("               Init I2C "));
  Wire.beginTransmission(0x76);
  error = Wire.endTransmission();
  if(error == 0){
      I2Cpresent = 1;
  }else{
      I2Cpresent = 0;
  }
  if(ECHO){
      Serial.print(" I2C is present ? ");
      if(ECHO && I2Cpresent)Serial.print(" YES ");
      if(ECHO && !I2Cpresent){
        Serial.print(" NO; error = "); Serial.print(error);
      }
      Serial.println();
  }

  //  init BME280
  if(ECHO)Serial.println(F("               Init BME280 "));
  ntentativi = 0;
  while(!bme.begin()&& ntentativi < 5){
      ntentativi++;
      if(ECHO)Serial.println("Could not find BME280 sensor!");
      delay(500);
  }
  if(ntentativi < 5){
    bme.begin();
    if(ECHO)Serial.println("BME280 sensor found!");
  }
 
//  Init ADS1115
  if(ECHO)Serial.println(F("               Init ADS1115 "));
  if(I2Cpresent){
     ads1115_0.begin(0x48);
     delay(1000);
     ads1115_0.setGain(GAIN_ONE);     // 1x gain     +/- 4.096V  1 digit =  0.125mV
  }

  //                             Init DS18B20
  if(ECHO)Serial.println(F("               Init DS18B20 "));
  sensors.begin();
  delay(2000);
  
  // Grab a count of devices on the wire
  numberOfDevices = sensors.getDeviceCount();
  if(ECHO){
     // locate devices on the bus
    Serial.print("Locating devices..."); 
    Serial.print("Found ");
    Serial.print(numberOfDevices, DEC);
    Serial.println(" devices.");
  // report parasite power requirements
    Serial.print("Parasite power is: "); 
    if (sensors.isParasitePowerMode()){
         Serial.println("ON");
    } 
    else{
      Serial.println("OFF");
    }
  }
  // Loop through each DS18B20cdevice, print out address
    for(int i=0; i < numberOfDevices; i++){
         if(sensors.getAddress(tempDeviceAddress, i)){
            if(ECHO){
              Serial.print("Found device "); Serial.print(i, DEC);
              Serial.print(" with address: "); printAddress(tempDeviceAddress);
              Serial.println();
            }
            // Only for DS18B20
            if(tempDeviceAddress[0] == 0x28){
                  if(ECHO){
                     Serial.print("Setting resolution to ");
                     Serial.println(TEMPERATURE_PRECISION, DEC);
                  }
                  sensors.setResolution(tempDeviceAddress, TEMPERATURE_PRECISION);
                  if(ECHO){
                       Serial.print("Resolution actually set to: ");
                       Serial.print(sensors.getResolution(tempDeviceAddress), DEC); 
                       Serial.println();
                   }
             }
        }else{
               if(ECHO){
                  Serial.print("Found ghost device at ");Serial.print(i, DEC);
                  Serial.print(" but could not detect address. Check power and cabling");
                }
        } 
  }
}
