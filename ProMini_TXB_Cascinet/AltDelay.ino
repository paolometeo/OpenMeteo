void altDelay(uint32_t Period){
//  Delay function
     float TimePassed2 = 0;
     float TimeOld2 = 0;     
     TimeOld2 = millis();
     TimePassed2 = millis()-TimeOld2;
     while(TimePassed2 < Period){
         TimePassed2 = millis()-TimeOld2;
     }
}
