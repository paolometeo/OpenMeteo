void Blinking(){
  // It Blinks the LED connected to LEDpin
    for(int i=0; i < 10; i++){
      digitalWrite(LEDpin,HIGH);
      altDelay(100);
      digitalWrite(LEDpin,LOW);
      altDelay(100);
  }
  //  Only for the ProMicroLoRa board 
  if(LEDpin == 17){
    digitalWrite(LEDpin,HIGH);
  }else{
    digitalWrite(LEDpin,LOW);
  }
}
