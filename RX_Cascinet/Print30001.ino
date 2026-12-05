void Print30001(){
/*
typedef struct packet30001{
int       RoughSM_1;  
int       PercW_1;  
};
AdafruitIO_Feed *SoilMoisture_1  =io.feed("SoilMoisture_1");
AdafruitIO_Feed *SoilMoiPerc_1 =io.feed("SoilMoiPerc_1");
AdafruitIO_Feed *SMbattery_1 =io.feed("SMbattery_1");
*/
  Serial.println(" SoilMoisture_1");
  /*
  int16_t Perc = minni.Data30001.PercW_1;
  if(Perc > 100)Perc = 100;
  if(Perc < 0)Perc = 0;
  */
  Serial.print(" RoughSM_1 "); Serial.println(minni.Data30001.RoughSM_1);
  Serial.print(" PercW_1 "); Serial.println(minni.Data30001.PercW_1);
//
  lcd.setCursor(0,2);
  lcd.print(minni.Data30001.RoughSM_1);lcd.print(" ");
  lcd.print(minni.Data30001.PercW_1);lcd.print(" ");

//  Transmission to the Internet Server
    TimePassed_Ada = millis() - TimeOld_Ada;    
    if(TrasmettiAda && ( TimePassed_Ada > Period_Ada)){
              SoilMoisture_1 ->  save(minni.Data30001.RoughSM_1);
              SoilMoiPerc_1  ->  save(minni.Data30001.PercW_1);
              SMbattery_1    ->  save(vBatTX);
//
           Serial.println("Inviato a Adafruit");   
           lcd.setCursor(0,3);
           lcd.print("Sent to the Server");
           TimeOld_Ada = millis();
  }
}
