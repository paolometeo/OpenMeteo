 /*
 ProMini_counter
 It counts pulses coming from digital pin 2 of Pro Mini, using Interrupt.
 It print the number of pulses in 60 seconds

 * Hardware: ProMini board (Arduino Pro Mini); 
 * USB Programming cable:   USB mini + FT232RL FTDI USB 3.3V TTL (switch on 3.3)
 * IDE Version: 2.3.3 or 1.8.19
 * IDE board:   Arduino Pro or ProMini  8 MHz  3.3
//  Warning:  before uploading this program close all the Serial Monitor windows

  Paolo Bonelli 31/10/2026
  
 */
volatile uint16_t n = 0;
uint16_t CPM = 0;
uint32_t Period = 60000;
uint32_t TimePassed = 0;
uint32_t TimeOld = 0;

 //*****************************************************
void setup(){

  Serial.begin(9600);
  delay(500);
  Serial.println(F("ProMini_counter"));
  pinMode(2,INPUT);

//  Settings Interrupt for negative pulse. count is the function to be called
  attachInterrupt(digitalPinToInterrupt(2),count,FALLING);
}
//******************************************
void loop(){
  TimePassed = millis()-TimeOld;
  if(TimePassed >= Period){
    CPM = n;
    Serial.print(F("Number of counts in 60 s: "));Serial.println(CPM);
    TimeOld = millis();
    n = 0;
  }
}

