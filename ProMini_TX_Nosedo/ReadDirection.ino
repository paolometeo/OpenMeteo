void readDirection(){
  float degree = 999.9;
  uint16_t dir = analogRead(pinDir);
  degree = float(dir) * 0.3345 - 8.3071;
  if (degree <= 0)degree = degree + 360.0;
  int angolo = nint(degree);
  if (angolo <= 0)angolo = angolo + 360;
  minni.Data41002.WD1 = angolo;
  if(ECHO){
   Serial.print(" Direction "); Serial.println(angolo);
  }
}
