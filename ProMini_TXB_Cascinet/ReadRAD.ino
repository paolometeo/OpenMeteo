void ReadRAD(){
  if(ECHO)Serial.println(F("               Read DavisRAD "));
  float cons = 1.67;  // mV per W/m2
  float SUM = 0;
  if(I2Cpresent){
  for(int i = 0; i < 10; i++){
    int16_t adc0 = ads1115_0.readADC_SingleEnded(pinRad);
    SUM = SUM + 0.125*float(adc0);
    if(ECHO){
        Serial.println(adc0);
    }
    altDelay(100);
  }
  SUM = SUM/10.0;
  if(ECHO){
     Serial.print("media (mV)     ");Serial.println(SUM,1);
  }
  SUM = SUM/(cons);  // conversion from mV to W/m2
  minni.Data41003.Rad = Nword(SUM*10);  // conversion from W/m2 to 0.1 W/m2
  }else{
    minni.Data41003.Rad = 9999;
  }
  if(ECHO){
     Serial.print("media (0.1 W/m2) ");Serial.println(minni.Data41003.Rad);
  }
}
