void wind(){
  /*
  Compute average wind speed in the last 1 min 
  */
//   Conversion from npulse to  m/s 
   float conv =  1.0058375;  // m of wind for one pulse/s (DAVIS)

   float WindSpeed = conv * npulse_1 /60.0;  // m/s
   if(ECHO){
    Serial.print("WindSpeed = "); 
    Serial.println(WindSpeed,1);
   }
}
