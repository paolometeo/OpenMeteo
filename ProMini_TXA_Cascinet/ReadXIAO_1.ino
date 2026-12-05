
//  Pluviometer
void readXIAO_1(){
  byte adc3H1 = 0;
  byte adc3L1 = 0;
  byte chksum = 0;
  
  byte NumberByte = 0;

//  This is a test for I2C continuity. 0 bytes comes from XIAO if I2C is interrupted
      NumberByte = Wire.requestFrom(TARGET_ID_1,3); // request 2 byte from slave device address 8
      if(ECHO){
         Serial.print(F("NumberByte XIAO_1 "));Serial.println(NumberByte);
      }
      if(NumberByte == 0){
        I2Cflag = 1;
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
      byte xorSum = adc3H1 ^ adc3L1;  // XOR
      if(xorSum != chksum){
//        TotalCount1 = TotalCountOld1;
         I2Cflag = 2;
         if(ECHO)Serial.println(F("chksum error from XIAO1"));
         return;
      }
/*       if(ECHO){
        Serial.println(adc3H1,HEX);
        Serial.println(adc3L1,HEX);
       }
       */
       TotalCount1 = word(adc3H1,adc3L1); 
 //      if(TotalCount1 > 60000)TotalCount1 = TotalCountOld1;
       if(ECHO){
//         Serial.print( "ADC: " );
//         Serial.print( adc3H1 );
//         Serial.print( " | " );
 //        Serial.print( adc3L1 );
         Serial.print(F("XIAO1 totalizzatore = "));Serial.println( TotalCount1 );
       }
        return;
}
