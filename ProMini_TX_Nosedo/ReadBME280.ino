void readBME280(){
  // This is a test for I2C continuity. bme.temp return NAN if I2C is interrupted
  float testTemp  = bme.temp();
  if(ECHO){
    Serial.print(" testTemp ");Serial.println(testTemp);
  }
  if(isnan(testTemp)){
    minni.Data41002.BMEtemp10 = 9999;
    minni.Data41002.BMEhum =  999;
    minni.Data41002.BMEpres10 = 0;   // pressure 999.9 is a valid value
    return;
  }
  delay(10);
    minni.Data41002.BMEtemp10 = nint(testTemp*10.0);
    minni.Data41002.BMEhum =    nint(bme.hum());
    minni.Data41002.BMEpres10 = nint(bme.pres()*10);
}
