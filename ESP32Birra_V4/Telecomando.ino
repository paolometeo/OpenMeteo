    void telecomando(int com){
      if(com == 111){
            digitalWrite(pinRele,HIGH);  // chiudi valvola
            lcd.print("Valv ");lcd.print("chiusa");
            Serial.println("Valvola chiusa");
            Valv = 1;
            Valvola    ->   save(Valv);
      } else if(com == 222){
          digitalWrite(pinRele,LOW);   // apre valvola
          lcd.print("Valv ");lcd.print("aperta");
          Serial.println("Valvola aperta");
          Valv = 2;
          Valvola    ->   save(Valv);
        }    
    }
