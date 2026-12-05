void altDelay(uint32_t Period){
// Function for delaying without use delay()
// Period in ms
     float TimePassed = 0;
     float TimeOld2 = 0;     
     TimeOld2 = millis();
     TimePassed = millis()-TimeOld2;
     while(TimePassed < Period){
         TimePassed = millis()-TimeOld2;
     }
}
