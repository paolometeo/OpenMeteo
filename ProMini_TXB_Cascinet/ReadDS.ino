  void ReadDS(){
   if(ECHO)Serial.println(F("               I read DS18B20 "));

//-------------- take measure from DS18B20
  float TempDal = 0;
  sensors.requestTemperatures(); // Send the command to get temperatures 
  for(int g = 0; g < numberOfDevices; g++){
         if(sensors.getAddress(tempDeviceAddress, g)){
            // Only for DS18B20
            if(tempDeviceAddress[0] == 0x28){
               TempDal = sensors.getTempC(tempDeviceAddress);
            }
        }
  }
   minni.Data41003.DStemp = Nint(TempDal*10);
   Serial.print(" DStemp ");Serial.println( minni.Data41003.DStemp);
 
}
