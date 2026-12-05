void onRequest(){
  // In order to transmit the value of n1, splits it into two byte
    byte valLow =  lowByte(n1);
    byte valHigh = highByte(n1);
    byte chksum = valLow ^ valHigh;  // XOR operation to transmit a chksum parameter
    if(ECHO){
      Serial.print(valLow,HEX);Serial.print(" "); Serial.print(valHigh,HEX);Serial.print(" ");Serial.println(chksum,HEX);
    }
    Wire.write(valHigh);
    Wire.write(valLow);
    Wire.write(chksum);
    // Blink yellow led
    digitalWrite(LED_BUILTIN, LOW);
    delay(500);
    digitalWrite(LED_BUILTIN, HIGH);
    delay(500);
}
