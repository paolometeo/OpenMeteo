//  Wind speed
void readXIAO_2(){
  byte adc3H1 = 0;
  byte adc3L1 = 0;
  byte chksum = 0;
 
  byte NumberByte = 0;
//  This is a test for I2C continuity. 0 bytes comes from XIAO if I2C is interrupted
      NumberByte = Wire.requestFrom(TARGET_ID_2,3); // request 3 byte from slave device address 8
      if(ECHO){
        Serial.print(F("NumberByte XIAO_2 "));Serial.println(NumberByte);
      }
      if(NumberByte == 0){
        I2Cflag = 3;
        return;
      }
      while(Wire.available() > 0) {
        adc3H1 = Wire.read();
        adc3L1 = Wire.read();
        chksum = Wire.read();
      }
      if(ECHO){
        Serial.print(F("adc3H1 "));Serial.println(adc3H1,HEX);
        Serial.print(F("adc3L1 "));Serial.println(adc3L1,HEX);
        Serial.print(F("chksum "));Serial.println(chksum,HEX);
      }
      byte xorSum = adc3H1 ^ adc3L1;
      if(xorSum != chksum){
          I2Cflag = 4;   // check sum error
        if(ECHO)Serial.println(F("chksum error from XIAO2"));
        return;
      }
       TotalCount2 = word(adc3H1,adc3L1); 
       if(ECHO){
         Serial.print(F("XIAO2 totalizzatore = ")); Serial.println( TotalCount2 );
        }
        return;
}
