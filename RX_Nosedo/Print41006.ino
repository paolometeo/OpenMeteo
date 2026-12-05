void Print41006(){

  Serial.println(" AutoReset System");
  Serial.print(" ResetOccurred? (10=NO; 20=Yes) "); Serial.println(minni.Data41006.ResetOccurred);
  Serial.print(" Flet41006     "); Serial.println(minni.Data41006.Flet41006);
  lcd.setCursor(0,2);
  lcd.print(minni.Data41006.ResetOccurred);lcd.print(" ");
  lcd.print(minni.Data41006.Flet41006);lcd.print(" ");
 
  if(TrasmettiAda){
     ResetOc   ->   save(minni.Data41006.ResetOccurred);
     n41006    ->   save(npacket);
  }
     lcd.setCursor(0,3);
         //  Fletcher control
     Serial.print("Length ");Serial.println(Length);
     uint16_t LenF = Length-2;
     uint16_t chk = ChecksumFletcher16(buf, LenF);
     if(chk > 60000)chk = 0;
     Serial.print(" chk ");Serial.print(chk);
     Serial.print(" Flet41006 ");Serial.println(minni.Data41006.Flet41006);

     if(chk != minni.Data41006.Flet41006){
       Serial.println(" Fletcher: Message with errors ");
       lcd.print("Message with errors");
       if(TrasmettiAda){
          FletReset ->   save(minni.Data41006.Flet41006);
       }
     }else{
       if(TrasmettiAda){
           Serial.println("Sent to AdafruitIO");   
           lcd.print("Sent to the Server");
       }
     }
     ID_TX = 0;
     for(int i = 0; i < MXVAR; i++){
            minni.bufVar[i] = 0;
     }         
     for(int i = 0; i < MXbuf; i++){
            buf[i] = 0;
     }  
}
