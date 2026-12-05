void Print41003(){
/*
//  41003; byte 8 + 14
//  ATTENZIONE mettere sempre prima i float, poi gli interi, poi le variabili byte, altrimenti decodifica male
struct packet41003{
int16_t        BMEtemp10_2;  // Temperature from BME280  in tenths of 1 degree Celsius (int16_t is for negative integer)
uint16_t       BMEhum_2;     // Humdity from BME280      in % (integer)
uint16_t       BMEpres10_2;  // Local atmospheric pressure from BME280  in tenths of 1 hPa
int16_t        DStemp;     // Temperature from DS18B20  in tenths of 1 degree Celsius (int16_t is for negative integer)
uint16_t       Rad;        // Solar radiation in tenths of Watt/m2
uint16_t       Fan;       //   Fan status
uint16_t       Flet_2;      // Fletcher parameter for check 
};

AdafruitIO_Feed *Temperature_2 =   io.feed("Temperature_2");
AdafruitIO_Feed *Humidity_2 =      io.feed("Humidity_2");
AdafruitIO_Feed *Pressure_2 =      io.feed("Pressure_2");
AdafruitIO_Feed *Dallas =          io.feed("Dallas");
AdafruitIO_Feed *RadDavis      =   io.feed("RadDavis");
AdafruitIO_Feed *Fan           =   io.feed("Fan");
AdafruitIO_Feed *Fletcher_2 =      io.feed("Fletcher_2");
AdafruitIO_Feed *Battery =         io.feed("Battery");

*/
  Serial.println(" Centralina BME280");
  Serial.print(" Temperature 0.1 deg C  "); Serial.println(minni.Data41003.BMEtemp10_2);
  Serial.print(" Humidity %             "); Serial.println(minni.Data41003.BMEhum_2);
  Serial.print(" Pressure 0.1 hPa       "); Serial.println(minni.Data41003.BMEpres10_2);
  Serial.print(" DStemp                 "); Serial.println(minni.Data41003.DStemp);
  Serial.print(" Rad  0.1 W/m2          "); Serial.println(minni.Data41003.Rad);
  Serial.print(" Fan  Status            "); Serial.println(minni.Data41003.Fan);
  Serial.print( " Fletcher_2            "); Serial.println(minni.Data41003.Flet_2);
  Serial.print( " Battery               "); Serial.println(vBatTX);
//
  lcd.setCursor(0,2);
  lcd.print(minni.Data41003.BMEtemp10_2);lcd.print(" ");
  lcd.print(minni.Data41003.BMEhum_2);lcd.print(" ");
  lcd.print(minni.Data41003.BMEpres10_2);lcd.print(" ");
  lcd.print(minni.Data41003.Flet_2);lcd.print(" ");
  if(!TrasmettiAda){
      lcd.setCursor(0,3);
      lcd.print(minni.Data41003.DStemp);lcd.print(" ");
      lcd.print(minni.Data41003.Rad);lcd.print(" ");
   }
//  Fletcher control
     Serial.print("Length ");Serial.println(Length);
     uint16_t LenF = Length-10;
     uint16_t chk = ChecksumFletcher16(minni.bufVar, LenF);
     Serial.print(" chk ");Serial.println(chk);
     if(chk != minni.Data41003.Flet_2){
       Serial.println(" Fletcher: Message with errors ");
       lcd.setCursor(0,3);
       lcd.print("Message with errors");
       Fletcher_2    ->   save(minni.Data41003.Flet_2);
       return;
     }

//  Transmission to the Internet Server
    TimePassed_Ada = millis() - TimeOld_Ada;    
    if(TrasmettiAda && ( TimePassed_Ada > Period_Ada)){

// Check for error messages:  Pressure cannot be 0!
// Just the last byte contains the value of I2Cflag from TX
    if(minni.Data41003.BMEpres10_2 == 0){
      Temperature_2    ->   save(0);
      Humidity_2       ->   save(0);
      Pressure_2       ->   save(0);
      Dallas           ->   save(0);
      RadDavis         ->   save(0);
      Fletcher_2       ->   save(0);
      Battery          ->   save(0);
  }else{
//  Check on the range
          float Temp = float(minni.Data41003.BMEtemp10_2)/10.0;
          if(Temp >= -30.0 && Temp <= 45.0){
              Temperature_2    ->   save(Temp);
          }
          if(minni.Data41003.BMEhum_2 >= 5 && minni.Data41003.BMEhum_2 <= 100){
                Humidity_2       ->   save(minni.Data41003.BMEhum_2);
          }
          float Pres =  float(minni.Data41003.BMEpres10_2)/10.0;
          if(Pres >= 900.0 && Pres <= 1050.0){
             Pressure_2       ->   save(Pres);
          }

           float Temp2 = float(minni.Data41003.DStemp)/10.0;
          if(Temp2 >= -30.0 && Temp2 <= 50.0){
              Dallas    ->   save(Temp2);
          }
         float RadD = float(minni.Data41003.Rad)/10.0;
              RadDavis    ->   save(RadD);
              Fan         ->   save(minni.Data41003.Fan);
              Battery     ->   save(vBatTX);

//
           Serial.println("Inviato a Adafruit");   
           lcd.setCursor(0,3);
           lcd.print("Sent to the Server");
           TimeOld_Ada = millis();
  }
 }
}
