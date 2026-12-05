void readDirection(){
  float degree = 999.9;
  uint16_t dir = analogRead(pinDir);
//  degree = float(dir) * 0.3345 - 8.3071;
  degree = float(dir) * 0.3317 - 1.8581;
 if (degree <= 0)degree = degree + 360.0;
  int angolo = nint(degree);
  if (angolo <= 0)angolo = angolo + 360;
  minni.Data41005.WD1 = angolo;
  if(ECHO){
   Serial.print(F("Direction ")); Serial.println(angolo);
  }
}
