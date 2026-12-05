void Print41004(){

  Serial.println(" Sistema DROPS");
  Serial.print(" Flusso1     "); Serial.println(minni.Data41004.flu1);
  Serial.print(" Flusso2     "); Serial.println(minni.Data41004.flu2);
  Serial.print(" voltageBatt "); Serial.println(minni.Data41004.vBatt);
  Serial.print(" Volume1     "); Serial.println(minni.Data41004.vol1);
  Serial.print(" Volume2     "); Serial.println(minni.Data41004.vol2);
  Serial.print(" Prof        "); Serial.println(minni.Data41004.Profond);
  Serial.print(" Valvola1    "); Serial.println(minni.Data41004.flagValvola1);
  Serial.print(" Valvola2    "); Serial.println(minni.Data41004.flagValvola2);
  Serial.print(" FletIdro    "); Serial.println(minni.Data41004.FletDrop);
 //
  lcd.setCursor(0,2);
  lcd.print(minni.Data41004.flu1);lcd.print(" ");
  lcd.print(minni.Data41004.flu2);lcd.print(" ");
  lcd.print(minni.Data41004.vBatt);lcd.print(" ");

//  Fletcher control
  Serial.print("Length ");Serial.println(Length);
  uint16_t LenF = Length-10;
  uint16_t chk = ChecksumFletcher16(minni.bufVar, LenF);
  Serial.print(" chk ");Serial.print(chk);
  Serial.print(" FletDrop ");Serial.print(minni.Data41004.FletDrop);
  if(chk != minni.Data41004.FletDrop){
       Serial.println(" Fletcher: Message with errors ");
       lcd.setCursor(0,3);
       lcd.print("Message with errors");
      if(TrasmettiAda){
       FletIdro    ->   save(minni.Data41004.FletDrop);
      }
       return;
  }else{
       Serial.println(" Message OK");
       lcd.setCursor(0,3);
       if(TrasmettiAda){
           int ndelay = 1000;
        delay(ndelay);
        Flusso1     ->   save(minni.Data41004.flu1);
        delay(ndelay);
        Flusso2     ->   save(minni.Data41004.flu2);
        delay(ndelay);
        VoltageBat  ->   save(minni.Data41004.vBatt);
        delay(ndelay);
        Volume1     ->   save(minni.Data41004.vol1);
        delay(ndelay);
        Volume2     ->   save(minni.Data41004.vol2);
        delay(ndelay);
        Prof        ->   save(minni.Data41004.Profond);
        delay(ndelay);
        Valvola1     ->   save(minni.Data41004.flagValvola1);
        delay(ndelay);
        Valvola2     ->   save(minni.Data41004.flagValvola2);
        Serial.println("Inviato a Adafruit");   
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
