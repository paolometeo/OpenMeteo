void ReadBME280(){
  // This is a test for I2C continuity. bme.temp return NAN if I2C is interrupted
  float testTemp  = bme.temp();
  if(ECHO){
    Serial.println(F("               Leggo BME280 "));
    Serial.print(" testTemp ");Serial.println(testTemp);
  }
  if(isnan(testTemp)){
    minni.Data41003.BMEtemp10 = 9999;
    minni.Data41003.BMEhum =  999;
    minni.Data41003.BMEpres10 = 0;   // pressure 999.9 is a valid value
    return;
  }
  delay(10);
    minni.Data41003.BMEtemp10 = Nint(testTemp*10.0);
    minni.Data41003.BMEhum =    Nint(bme.hum());
    minni.Data41003.BMEpres10 = Nint(bme.pres()*10);
}
