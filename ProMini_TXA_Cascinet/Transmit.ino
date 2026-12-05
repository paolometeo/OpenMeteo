void Transmit(){

//  read battery voltage
  uint16_t vBatTX = Battery(); 
  Serial.println(vBatTX);
  
  // Build the header of the buf[] array
  buf[0]=lowByte(ID_TX);
  buf[1]=highByte(ID_TX);
  buf[2]=lowByte(Length);
  buf[3]=highByte(Length);
  buf[4]=lowByte(vBatTX);
  buf[5]=highByte(vBatTX);
  buf[6]=lowByte(npacket);
  buf[7]=highByte(npacket);
//
// Build the quality control parameter Flet
  uint16_t LenF = Length-10;
  uint16_t chk = ChecksumFletcher16(minni.bufVar, LenF);
  minni.Data41005.Flet = chk;

//  fill the buf[] array with the variable array (bufVar[])
for(uint16_t i = 8; i < Length; i++){
  buf[i] = minni.bufVar[i-8];
}
  
/* Transmission

Writing
Write data to the packet. Each packet can contain up to 255 bytes.
```arduino LoRa.write(byte);
LoRa.write(buffer, length); ``` * byte - single byte to write to packet
or
•buffer - data to write to packet
•length - size of data to write
Returns the number of bytes written.
Note: Other Arduino Print API's can also be used to write data into the packet
*/
  if(ECHO)Serial.println(F("Sending..."));
//  rf95.send((uint8_t *)buf, Length);
if(ECHO)Serial.print(F("Start time (ms)  "));
if(ECHO)Serial.println(millis());
  LoRa.beginPacket();                   // start packet
  LoRa.write(buf, Length); //``` * byte - single byte to write to packet
  LoRa.endPacket();                     // finish packet and send it
  if(ECHO)Serial.print(F("End time (ms) "  ));
  if(ECHO)Serial.println(millis());
  altDelay(10);
  if(ECHO)Serial.println(F("packet complete "));
  if(ECHO){
   Serial.print(F("Message HEX     "));
    for(uint16_t g = 0; g < Length; g++){
       Serial.print(buf[g],HEX);Serial.print(" ");
    }
    Serial.println();
    Serial.print(F(" Message Decimal "));
    Serial.print(ID_TX);Serial.print(" ");Serial.print(Length);Serial.print(" ");
    Serial.print(vBatTX);Serial.print(" ");Serial.print(npacket);
    Serial.println();
    Serial.println(F("WS1,WS10,WD1,RF5,RF60,RFcum,Fletcher"));
//   
  //  Variable values 
    Serial.print(minni.Data41005.WS1);Serial.print(" ");
    Serial.print(minni.Data41005.WS10);Serial.print(" ");
    Serial.print(minni.Data41005.WD1);Serial.print(" ");        
    Serial.print(minni.Data41005.RF5);Serial.print(" ");
    Serial.print(minni.Data41005.RF60);Serial.print(" "); 
    Serial.print(minni.Data41005.RFcum);Serial.print(" ");       // Rainfall cumulated in tenths of 1 mm
    Serial.print(minni.Data41005.Flet);Serial.print(" "); 
    Serial.println();       
   }
  //  increase the packet number
  npacket++;
  if(npacket > 60000){
    npacket = 0;
  }
  for(uint16_t g = 0; g < MXbuf; g++){
       buf[g]=0;
  }
// Blinking
  Blinking();
}
