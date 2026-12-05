void Action(){

//  Identification and re-transmission 
         if(ID_TX == ID1){
              Print41003();
         }else if(ID_TX == ID2){
              Print41005();
         }else if(ID_TX == ID3){
              Print30001();
         }else{
               Serial.println(" ID_TX not permitted ");
         }
         for(int i = 0; i < MXVAR; i++){
            minni.bufVar[i] = 0;
         }         
  }
