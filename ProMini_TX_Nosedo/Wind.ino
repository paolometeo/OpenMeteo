void wind(){
  /*
  Compute average wind speed in the last 1 min and in the last 10 min
  */
//   Conversion from npulse to  m/s 
   float conv =  1.0058375;  // m of wind for one pulse/s

// Conversion  from npulse to m/s
   if(npulse_2 == 9999){
     minni.Data41002.WS1 = 0;
   }else{
  // Compute the wind of last 1 min
      minni.Data41002.WS1 = nint(float(npulse_2) * conv / 60.0);
   }

//  Compute the wind of last 10 min
  // Shift
   for (byte i= 0; i < 9; i++){
     nvett_WS10[i]  =  nvett_WS10[i+1];
   }
   //  update value
   if(npulse_2 == 9999){
     nvett_WS10[9] = 0;
   }else{
     nvett_WS10[9] = npulse_2;
   }

   // print array
   if(ECHO){
      Serial.println("Wind 10");
      for (byte i= 0; i < 10; i++){
         Serial.print(nvett_WS10[i]);Serial.print(" ");
      }
      Serial.println();
   }

 //  Compute the sum of  the ten values
   minni.Data41002.WS10 = 0;
   for (byte i= 0; i < 10; i++){
     minni.Data41002.WS10 = minni.Data41002.WS10 + nvett_WS10[i];
   }
   // Compute the average
   minni.Data41002.WS10 = nint(float(minni.Data41002.WS10)/10.0);

//  Controlla se ci sono picchi strani
  if(ECHO){
      Serial.println("Controllo");
  }
  for (byte i= 0; i < 10; i++){
         int diff = nvett_WS10[i] - minni.Data41002.WS10;
         diff = abs(diff);
         if(diff > 10){
          nvett_WS10[i] = minni.Data41002.WS10;
         }
  }
//
 //  Ri-Compute the sum of  the ten values
   minni.Data41002.WS10 = 0;
   for (byte i= 0; i < 10; i++){
     minni.Data41002.WS10 = minni.Data41002.WS10 + nvett_WS10[i];
   }
   // Compute the average
   minni.Data41002.WS10 = nint(float(minni.Data41002.WS10)/10.0);

// Conversion  from npulse to m/s
   minni.Data41002.WS10 = nint(float(minni.Data41002.WS10) * conv / 60.0);
}
