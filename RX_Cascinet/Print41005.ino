void Print41005(){
/*
//  41005;          byte 8 + 16; 
//  ATTENZIONE mettere sempre prima i float, poi gli interi, poi le variabili byte, altrimenti decodifica male
typedef struct packet41005{
uint16_t       WS1;        // Average Wind speed in the last 1 minute   (m/s)
uint16_t       WS10;       // Average Wind speed in the last 10 minutes (m/s)
uint16_t       WD1;        // Istantaneous wind direction every 1 minute (degree)
uint16_t       RF5;        // Rainfall amount in 5 minutes in tenths of 1 mm
uint16_t       RF60;       // Rainfall amount in 60 minutes in tenths of 1 mm
uint16_t       RFcum;      // Rainfall cumulated in tenths of 1 mm
uint16_t       LEA;      // Leaf Wetness (0 - 1023)
uint16_t       Flet;       // Fletcher parameter for check 
};
AdafruitIO_Feed *WindSpeed_1  =io.feed("WindSpeed_1");
AdafruitIO_Feed *WindSpeed_10 =io.feed("WindSpeed_10");
AdafruitIO_Feed *WindDir      =io.feed("WindDir");
AdafruitIO_Feed *Rain_5       =io.feed("Rain_5");
AdafruitIO_Feed *Rain_60      =io.feed("Rain_60");
AdafruitIO_Feed *Rain_cum     =io.feed("Rain_cum");
AdafruitIO_Feed *LeafWet     =io.feed("LeafWet");
AdafruitIO_Feed *Flet5        =io.feed("Flet5");

*/
  Serial.println(" Centralina PluvioAnemo");
  Serial.print(" WS1   "); Serial.println(minni.Data41005.WS1);
  Serial.print(" WS10  "); Serial.println(minni.Data41005.WS10);
  Serial.print(" WD1   "); Serial.println(minni.Data41005.WD1);
  Serial.print(" RF5   "); Serial.println(minni.Data41005.RF5);
  Serial.print(" RF60  "); Serial.println(minni.Data41005.RF60);
  Serial.print(" RFcum "); Serial.println(minni.Data41005.RFcum);
  Serial.print(" LEA "); Serial.println(minni.Data41005.LEA);
  Serial.print(" Flet  "); Serial.println(minni.Data41005.Flet);
//
  lcd.setCursor(0,2);
  lcd.print(minni.Data41005.WS1);lcd.print(" ");
  lcd.print(minni.Data41005.WS10);lcd.print(" ");
  lcd.print(minni.Data41005.WD1);lcd.print(" ");
  lcd.print(minni.Data41005.RF5);lcd.print(" ");
  if(!TrasmettiAda){
      lcd.setCursor(0,3);
      lcd.print(minni.Data41005.RFcum);lcd.print(" ");
      lcd.print(minni.Data41005.Flet);lcd.print(" ");
   }
//  Fletcher control
     Serial.print("Length ");Serial.println(Length);
     uint16_t LenF = Length-10;
     uint16_t chk = ChecksumFletcher16(minni.bufVar, LenF);
     Serial.print(" chk ");Serial.println(chk);
     if(chk != minni.Data41005.Flet){
       Serial.println(" Fletcher: Message with errors ");
       lcd.setCursor(0,3);
       lcd.print("Message with errors");
       Flet5    ->   save(minni.Data41005.Flet);
       return;
     }

//  Transmission to the Internet Server
    TimePassed_Ada = millis() - TimeOld_Ada;    
    if(TrasmettiAda && ( TimePassed_Ada > Period_Ada)){
 //   Check on the range
          if(minni.Data41005.WD1 > 0 && minni.Data41005.WD1 <= 360){
              WindDir        ->   save(minni.Data41005.WD1);
          }
//  Check on the variation of rain
          float rain5 = float(minni.Data41005.RF5)/10.0;
          float diff = rain5 - rain5_old;
          if(diff > 10)rain5 = 0;
          if(rain5 >= 0 && rain5 <= 30.0){
              Rain_5         ->   save(rain5);
          }
          rain5_old = rain5;
          float rain60 = float(minni.Data41005.RF60)/10.0;
          diff = rain60 - rain60_old;
          if(diff > 50)rain60 = 0;
          if(rain60 >= 0 && rain60 <= 200.0){
              Rain_60        ->   save(rain60);
          }
          rain60_old = rain60;
//
          float Cum = float(minni.Data41005.RFcum)/10.0;
          if(Cum >= CumOld){
             Rain_cum  -> save(Cum);
          }
          CumOld = Cum;
//
          WindSpeed_1    ->   save(minni.Data41005.WS1);
          WindSpeed_10    ->   save(minni.Data41005.WS10);
          Serial.println("Inviato a Adafruit");   
           lcd.setCursor(0,3);
           lcd.print("Sent to the Server");
//         
           LeafWet  -> save(minni.Data41005.LEA);
           TimeOld_Ada = millis();
 }
}
