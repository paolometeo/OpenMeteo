void rain(){
float factPluv = 3;    // transform count into tenth of mm  pluviometer MISOL

/*
 Compute mm of rain in the last 5 min and in the last 60 min
*/
//   2 tenths of a millimeter for 1 pulse coming from pluviometer per Davis
//   int conv = 2;

  // Shift of one element in nvett
   for (byte i= 0; i < 4; i++){
     nvett_RF5[i]  =  nvett_RF5[i+1];
   }
   // put the new data in the last element of nvett
   if(npulse_1 == 9999){
     nvett_RF5[4] = 0;
   }else{
      nvett_RF5[4] = npulse_1;  
      RainCum = RainCum + npulse_1;  // RainCum contain the cumulated number of pulse
   }
  /*
   //  Check data: more then 50 pulse between 2 close values is an error
    for (byte i= 0; i < 4; i++){
     int diff = nvett_RF5[i+1] -nvett_RF5[i];
     if(diff >= 50)nvett_RF5[i+1] = 0;
    }
*/
   if(ECHO){
    Serial.println("Rain 5");
    for (byte i= 0; i < 5; i++){
     Serial.print(nvett_RF5[i]);Serial.print(" ");
    }
    Serial.println();
   }
   // Assign to the variable in packet the sum of the 5 values
   minni.Data41005.RF5 = 0;
   for (byte i= 0; i < 5; i++){
     minni.Data41005.RF5 = minni.Data41005.RF5 + nvett_RF5[i];
   }
   // Shift of one element in nvett
   for (byte i= 0; i < 59; i++){
     nvett_RF60[i]  =  nvett_RF60[i+1];
   }
   if(npulse_1 == 9999){
     nvett_RF60[59] = 0;
   }else{
     nvett_RF60[59] = npulse_1;
   }
   if(ECHO){
    Serial.println("Rain 60");
    for (byte i= 0; i < 30; i++){
     Serial.print(nvett_RF60[i]);Serial.print(" ");
    }
    Serial.println();
    for (byte i= 30; i < 60; i++){
     Serial.print(nvett_RF60[i]);Serial.print(" ");
    }
    Serial.println();
   }
    // Assign to the variable in packet the sum of the 60 values
   minni.Data41005.RF60 = 0;
   for (byte i= 0; i < 60; i++){
     minni.Data41005.RF60 = minni.Data41005.RF60 + nvett_RF60[i];
   }

// Conversion  from npulse to mm
  minni.Data41005.RFcum = RainCum * factPluv;
  if(minni.Data41005.RFcum > 65000)minni.Data41005.RFcum = 0;
  minni.Data41005.RF5 = minni.Data41005.RF5 * factPluv;
  minni.Data41005.RF60 = minni.Data41005.RF60 * factPluv;
}
