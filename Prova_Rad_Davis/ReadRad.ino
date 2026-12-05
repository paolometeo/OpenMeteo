void ReadRAD(){
  Serial.println(F("               Read DavisRAD "));
  float cons = 1.67;  // mV per W/m2 from the DAVIS Tech Specification
  float SUM = 0;
  // ten samples average
  if(I2Cpresent){
  for(int i = 0; i < 10; i++){
    int16_t adc0 = ads1115_0.readADC_SingleEnded(pinRad);  // ADS1115 output in digit
    SUM = SUM + 0.125*float(adc0);  // ADS1115 output in mV
    Serial.println(adc0);
    delay(500);
  }
  SUM = SUM/10.0;
  Serial.print("10 sample average (mV)     ");Serial.println(SUM,1);
  SUM = SUM/(cons);  // conversion from mV to W/m2
  Serial.print("10 sample average W/m2) ");Serial.println(SUM,1);
  }
}
