void Print41002(){

  Serial.println(" Centralina DAVIS");
  Serial.print(" Temperature 0.1 deg C  "); Serial.println(minni.Data41002.BMEtemp10);
  Serial.print(" Humidity %             "); Serial.println(minni.Data41002.BMEhum);
  Serial.print(" Pressure 0.1 hPa       "); Serial.println(minni.Data41002.BMEpres10);
  Serial.print(" WindSpeed_1  m/s       "); Serial.println(minni.Data41002.WS1);
  Serial.print(" Pulse2                 "); Serial.println(minni.Data41002.Pulse2);
  Serial.print(" WindSpeed_10  m/s      "); Serial.println(minni.Data41002.WS10);
  Serial.print(" WindDir  degree        "); Serial.println(minni.Data41002.WD1);
  Serial.print(" Rain_5 0.1 mm          "); Serial.println(minni.Data41002.RF5);
  Serial.print(" Rain_60 0.1 mm         "); Serial.println(minni.Data41002.RF60);
  Serial.print(" Rain Cum 0.1 mm         "); Serial.println(minni.Data41002.RFcum);
  Serial.print( " Fletcher41002          "); Serial.println(minni.Data41002.Flet41002);
//
  lcd.setCursor(0,2);
  lcd.print(minni.Data41002.BMEtemp10);lcd.print(" ");
  lcd.print(minni.Data41002.BMEhum);lcd.print(" ");
  lcd.print(minni.Data41002.BMEpres10);lcd.print(" ");
  lcd.print(minni.Data41002.Flet41002);lcd.print(" ");
  if(!TrasmettiAda){
      lcd.setCursor(0,3);
      lcd.print(minni.Data41002.WS1);lcd.print(" ");
      lcd.print(minni.Data41002.WD1);lcd.print(" ");
      lcd.print(minni.Data41002.RF5);
  }
//  Fletcher control
     Serial.print("Length ");Serial.println(Length);
     uint16_t LenF = Length-10;
     uint16_t chk = ChecksumFletcher16(minni.bufVar, LenF);
     Serial.print(" chk ");Serial.print(chk);
     Serial.print(" Flet41002 ");Serial.print(minni.Data41002.Flet41002);
     if(chk != minni.Data41002.Flet41002){
       Serial.println(" Fletcher: Message with errors ");
       lcd.setCursor(0,3);
       lcd.print("Message with errors");
       if(TrasmettiAda){
       Fletcher41002    ->   save(minni.Data41002.Flet41002);
       }
       return;
     }

//  Transmission to the Internet Server
//    TimePassed_Ada = millis() - TimeOld_Ada;    
//    if(TrasmettiAda && ( TimePassed_Ada > Period_Ada)){
    if(TrasmettiAda){

//  Check on the range
          float Temp = float(minni.Data41002.BMEtemp10)/10.0;
          if(Temp >= -30.0 && Temp <= 45.0 && minni.Data41002.BMEtemp10 != 0){
              Temperature    ->   save(Temp);
          }
          if(minni.Data41002.BMEhum >= 5 && minni.Data41002.BMEhum <= 100 && minni.Data41002.BMEhum != 0){
                Humidity       ->   save(minni.Data41002.BMEhum);
          }
          float Pres =  float(minni.Data41002.BMEpres10)/10.0;
          if(Pres >= 900.0 && Pres <= 1050.0 && minni.Data41002.BMEpres10 != 0){
             Pressure       ->   save(Pres);
          }
          if(minni.Data41002.WD1 > 0 && minni.Data41002.WD1 <= 360){
              WindDir        ->   save(minni.Data41002.WD1);
          }

//  Check on the variation of rain
          float rain5 = float(minni.Data41002.RF5)/10.0;
          float diff = rain5 - rain5_old;
          if(diff > 10)rain5 = 0;
          if(rain5 >= 0 && rain5 <= 30.0){
              Rain_5         ->   save(rain5);
          }
          rain5_old = rain5;
//
          float rain60 = float(minni.Data41002.RF60)/10.0;
          diff = rain60 - rain60_old;
          if(diff > 50)rain60 = 0;
          if(rain60 >= 0 && rain60 <= 200.0){
              Rain_60        ->   save(rain60);
          }
          rain60_old = rain60;
//
          float Cum = float(minni.Data41002.RFcum)/10.0;
          if(Cum >= Cum_Old){
            RainCum  -> save(Cum);
          }
          Cum_Old = Cum;
//
          WindSpeed_1    ->   save(minni.Data41002.WS1);
          Pulse2         ->   save(minni.Data41002.Pulse2);
//
          WindSpeed_10    ->   save(minni.Data41002.WS10);
//
          Battery2 ->  save(vBatTX);
//
           Serial.println("Inviato a Adafruit");   
           lcd.setCursor(0,3);
           lcd.print("Sent to the Server");
  //         TimeOld_Ada = millis();
  }
    ID_TX = 0;
  for(int i = 0; i < MXVAR; i++){
            minni.bufVar[i] = 0;
  }         
  for(int i = 0; i < MXbuf; i++){
            buf[i] = 0;
  }  
}
