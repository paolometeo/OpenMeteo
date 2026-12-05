void count1(){
 n1++;
 if(n1 > 60000)n1 = 0;
 if(ECHO) Serial.println(n1);
}
