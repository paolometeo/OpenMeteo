void readLEA(){
  int analog = analogRead(pinLEA);
  minni.Data41005.LEA = analog;
  if(ECHO){
   Serial.print(F("LEA ")); Serial.println(minni.Data41005.LEA);
  }

}