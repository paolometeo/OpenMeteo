void SensInit(){
// Test the I2C
  Wire.begin();
  Serial.println(F("               Init I2C "));
  Wire.beginTransmission(0x48);  // ADS1115 address 
  error = Wire.endTransmission();
  
  if(error == 0){
      I2Cpresent = 1;
  }else{
      I2Cpresent = 0;
  }
  Serial.print(" I2C is present ? ");
  if(I2Cpresent)Serial.print(" YES ");
  if(!I2Cpresent){
      Serial.print(" NO; error = "); Serial.print(error);
      return;
  }
  Serial.println();

//  Init ADS1115
  Serial.println(F("               Init ADS1115 "));
  if(I2Cpresent){
     ads1115_0.begin(0x48);  // Init ADS1115
     delay(1000);
//  GAIN_ONE is a constant in the ADS1115 library. It means that 1 digit = 0.125mV
//  The Radiometer has a maximum output of 1800 W/m2 that means 
//  1800*1.67 = 3006 mV = 24048 digit
     ads1115_0.setGain(GAIN_ONE);     
  }
}
