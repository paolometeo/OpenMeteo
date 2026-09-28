//  THis programm works on this Hardware
//  LilyGo ESP32 LoRa T3_V1.6.1 
//  Display LCD I2C 20 x 4
//
// In the folder board_defs.h  you can comment/decomment pin setting for the board used
//
//  You can input WiFi credentials by means of your Internet Browser at the URL http://192.168.4.1/
//
//
//  AdafruitIO credentials are in the ServerConfig.h
//
//  Use Arduino IDE 2.0.3 Board setting: TTGO LoRa32-OLED
//  Oled display doesn't work in this application
//
// https://www.settorezero.com/wordpress/lora_lorawan_lilygo_ttgo_lora32_esp32/
//  https://dronebotworkshop.com/wifimanager/
//
//  Creare su AdafruiIO un feed "digital".  
//  Quando si vuole chiudere la valvola e lasciarla sempre chiusa, inserire nel feed 
//  il numero 222. 
//  Quando si vuole far controllare la valvola dai sensori di temperatura, inserire 111.
/////////////////////////////////////////////////////////////////
#include <OneWire.h>
#include <DallasTemperature.h>
// Data wire is plugged TO GPIO 4
#define ONE_WIRE_BUS 4
OneWire oneWire(ONE_WIRE_BUS);
#define pinRele      13  // no il 12, fa casino
#define TRIGGER_PIN  0

// Setup a oneWire instance to communicate with any OneWire devices (not just Maxim/Dallas temperature ICs)
// Pass our oneWire reference to Dallas Temperature. 
DallasTemperature sensors(&oneWire);

// Number of temperature devices found
int numberOfDevices = 0;

// We'll use this variable to store a found device address
DeviceAddress tempDeviceAddress; 

//#include <SPI.h>
// https://github.com/sandeepmistry/arduino-LoRa
// https://github.com/sandeepmistry/arduino-LoRa/blob/master/API.md
#include "board_defs.h" // in this header I've defined the pins used by the board
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_SSD1306.h> // by ThingPulse
Adafruit_SSD1306 display(128, 64, &Wire, OLED_RST);  

#include <WiFiManager.h> // https://github.com/tzapu/WiFiManager
#include "AdafruitIO_WiFi.h"
#include "ServerConfig.h"
#include <LiquidCrystal_I2C.h>
//
//https://randomnerdtutorials.com/esp32-save-data-permanently-preferences/
// This library is “installed” automatically when you install the ESP32 boards 
// in your Arduino IDE.
#include <Preferences.h>
Preferences preferences;
LiquidCrystal_I2C lcd(0x27,20,4); 
AdafruitIO_WiFi io(IO_USERNAME, IO_KEY,"","");
// Creo il feed per il telecomando
AdafruitIO_Feed *digital = io.feed("digital");
// Time out for connecting to WiFi
float TimePassed = 0;
float TimeOld = 0;
long TimePassed1 = 0;
long TimeOld1 = 0;

// Minimum time between two transmission to Adafruit for Ada
float TimePassed_Ada = 0;    
float TimeOld_Ada = 0;
int Valv = 0;
////////////////////////////////////////////////////////////
long Period_Ada = 10000;    // ms  ritardo tra due loop
float soglia_min = 22.0;
float soglia_max = 22.2;
////////////////////////////////////////////////////////////
#define CONNECTION_TIMEOUT 30 // prima era 10
byte demand = 0;
byte  flgwifi = 0;
uint32_t nRestart = 0;
int comando = 0;
////////////////////////////////////
byte  TrasmettiAda = 1;   // if 0 it doesn't connect to WiFi and Adafruit
byte  nowifi = 0;
/////////////////////////////////////
float temp[2];  // temp[0]:   temp[1]:
AdafruitIO_Feed *Temperature_0 =  io.feed("Temperature_0");
AdafruitIO_Feed *Temperature_1 =  io.feed("Temperature_1");
AdafruitIO_Feed *Valvola =  io.feed("Valvola");

void setup() {
  delay(5000);
  preferences.begin("my-app", false);
  nRestart = preferences.getUInt("nRestart", 0);
 //preferences.clear();
  //preferences.end();
  nRestart++;
  if(nRestart > 1000)nRestart = 0;
  preferences.putUInt("nRestart", nRestart);
  preferences.end();
  pinMode(TRIGGER_PIN, INPUT_PULLUP); 
  pinMode(pinRele,OUTPUT);
  digitalWrite(pinRele,HIGH);
  //  Begin LCD
  Wire.begin(21,22);  //  Schede nuove  TTGO LoRa32 SX1276 con OLED
  delay(1000);
  lcd.init();                      // initialize the lcd 
  delay(1000);
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("ESP32Birra_V4");
  lcd.setCursor(0,1);
  lcd.print("nRestart: ");lcd.print(nRestart);
  delay(5000);
  //  Begin Serial Monitor
  Serial.begin(115200);
  while (!Serial);
  delay(500);
  Serial.print("nRestart ");Serial.println(nRestart);
  Serial.println("ESP32Birra_V2");
  
 // pinMode(LED,OUTPUT); // Green Led
//  pinMode(VBAT,INPUT); // Input for Battery Voltage
  lcd.setCursor(0,2);  

  //  Choose if you want WiFi
  lcd.clear();
  lcd.print("Don't want WiFi ?");
  lcd.setCursor(0,1); 
  lcd.print("Push button if Yes");
  lcd.setCursor(0,2); 
  lcd.print("within 5s");
  demand = 0;    
  demand = PushButt(5000);  // =1 if you push button within 5 s
  Serial.print("demand ");Serial.println(demand);
  lcd.setCursor(0,3); 
  if(demand){
       nowifi = 1;
       TrasmettiAda = 0;
       lcd.print("You choose No WiFi");
       Serial.println("You choose No WiFi");
  }else{
      nowifi = 0;
      TrasmettiAda = 1;
      lcd.print("You choose WiFi");
      Serial.println("You choose WiFi");
   }
   delay(3000);
//
  if(TrasmettiAda  && !nowifi){
    
//  Begin WiFi connection
      Serial.println("Inizio Collegamento WiFi");
      WiFi.mode(WIFI_STA);
      Serial.print("Connecting to WiFi, WiFI_STA ");
      Serial.println(WIFI_STA);
      Serial.println();
      Serial.print("Wait for WiFi... ");Serial.println(WIFI_SSID);
      lcd.clear();  
      lcd.print("Connecting to WiFi");
      delay(3000);
      
  //WiFiManager, Local intialization. Once its business is done, there is no need to keep it around
      WiFiManager wm;
      wm.setConfigPortalTimeout(120);  // 120 secondi prima era 60 secondi
// reset settings - wipe stored credentials for testing
 // these are stored by the esp library
 //       String ssdi = wm.getDefaultAPName();
 //      Serial.println(ssdi);       

    Serial.println("Push button for input within 5 sec");
    lcd.clear();
    lcd.print("Push button to enter");
    lcd.setCursor(0,1); 
    lcd.print("credential within 5s");
     demand = 0;    
     demand =    PushButt(5000);  // =1 if you push button within 5 s
    Serial.print("demand ");Serial.println(demand);
    lcd.setCursor(0,2); 
    if(demand){
      wm.resetSettings();
      lcd.print("Connecting to ESP32");
    }else{
      lcd.print("Connecting old SSID");
    }
   
   // Automatically connect using saved credentials,
    // if connection fails, it starts an access point with the specified name ( "ESP32"),
    // if empty will auto generate SSID, if password is blank it will be anonymous AP (wm.autoConnect())
    // then goes into a blocking loop awaiting configuration and will return success result
    bool res;
    // res = wm.autoConnect(); // auto generated AP name from chipid
    //    put a password for AutoconnectAP
    // res = wm.autoConnect("AutoConnectAP", "password"); // with password
       Serial.println(" chiamo autoconnect");
       res = wm.autoConnect("ESP32AP"); // with no password
       Serial.println(WIFI_SSID);
       Serial.print(" res ");Serial.println(res);
       lcd.setCursor(0,3); 
       lcd.print("Wait for WiFi");
       delay(3000);
       int timeout_counter = 0;
       while(WiFi.status() != WL_CONNECTED){
        delay(200);
        timeout_counter++;
        if(timeout_counter >= CONNECTION_TIMEOUT*5){
          Serial.println(" ESP-restart ");
          ESP.restart();
        }
       }
       delay(3000);
       if(!res) {
          Serial.println("Failed to connect");
          lcd.print("Failed to connect");       
          flgwifi = 0;
          TrasmettiAda = 0;       
       }else {
        //if you get here you have connected to the WiFi    
          Serial.println("connected...yeey :)");
          lcd.setCursor(0,3);
          lcd.print("Connected!!        ");     
          flgwifi = 1;    
       }
       Serial.println(TrasmettiAda,DEC);
       delay(3000);
    }  //  You haven't choosen WiFi
    else{
    lcd.setCursor(0,1); 
    }
  Serial.print("Trasmetti_Ada ");Serial.println(TrasmettiAda,DEC);
  Serial.print("nowifi ");Serial.println(nowifi,DEC);
  delay(3000);

// Connecting to Adafruit
 if(TrasmettiAda && !nowifi){  
  lcd.clear();
  lcd.print("Connecting Adafruit");
  lcd.setCursor(0,1);
  Serial.print("Connecting to Adafruit IO with User:"); 
  Serial.print(IO_USERNAME);Serial.print(" ");Serial.println(IO_KEY);
  io.connect();    
  TimeOld = millis();
  while ((io.status() < AIO_CONNECTED)){
      Serial.println(io.status());
      Serial.println(io.statusText());
      TimePassed = millis() - TimeOld;
      if(TimePassed > 20000){
         TrasmettiAda = 0; 
         break;
      }
      delay(500);
    }
    if(TrasmettiAda){
       Serial.print("Connecting to Adafruit IO with User:"); 
       Serial.print(IO_USERNAME);Serial.print(" ");Serial.println(IO_KEY);
       lcd.print("Connected!!        ");
       lcd.setCursor(0,2);
       lcd.print(IO_USERNAME);       
    }else{
      Serial.println("Failed to connect to Adafruit");
      lcd.print("No Adafruit Server");
      ESP.restart();
    }      
//  print on display
         Serial.print("IP address: ");
         Serial.println(WiFi.localIP());         
         lcd.setCursor(0,3);      
         lcd.print(WiFi.localIP());   
         Serial.print(" io.status ");
 }
 
// Start up the library Dallas and find the temperature sensors
  sensors.begin();
  int g = 0;
  while(numberOfDevices == 0){
  // Grab a count of devices on the wire
  numberOfDevices = sensors.getDeviceCount();
   Serial.print("Locating devices...");
  Serial.print("Found ");
  Serial.print(numberOfDevices, DEC);
  Serial.println(" devices.");
  g++;
  if(g > 10)break;
  }
  // locate devices on the bus
  Serial.print("Locating devices...");
  Serial.print("Found ");
  Serial.print(numberOfDevices, DEC);
  Serial.println(" devices.");
  
  // Loop through each device, print out address
  for(int i=0;i<numberOfDevices; i++){
    // Search the wire for address
    if(sensors.getAddress(tempDeviceAddress, i)){
      Serial.print("Found device ");
      Serial.print(i, DEC);
      Serial.print(" with address: ");
      printAddress(tempDeviceAddress);
      Serial.println();
    } else {
      Serial.print("Found ghost device at ");
      Serial.print(i, DEC);
      Serial.print(" but could not detect address. Check power and cabling");
    }
  }
  lcd.clear();
  lcd.print("min ");lcd.print(soglia_min,1);lcd.print(" max ");lcd.print(soglia_max,1);
  // set up a message handler for the 'relay' feed.
  // the handleMessage function (defined below)
  // will be called whenever a message is
  // received from adafruit io
 // io.connect();
  digital -> onMessage(handleMessage);

  // we are connected
  Serial.println();
  Serial.println(io.statusText());

  // Get the last known value from the feed
  digital->get();
  Serial.println("get");
}

//////////////////////////////////////////////// 
void loop() {

//   Controlla il collegamento con Adafruit, se interrotto fa il reset

     if(TrasmettiAda){
          int pippo =   io.run();
          if(pippo != 21){
              Serial.print("statusText ");Serial.println(io.statusText());
              lcd.setCursor(0,2);
              lcd.print("No connection");
              lcd.setCursor(0,3);
              lcd.print("Restarting...");
              delay(3000);
              ESP.restart();
              delay(10000);
          }
      }
      
// Legge temperature
      sensors.requestTemperatures(); // Send the command to get temperatures
  
  // Loop through each device, print out temperature data
  for(int i=0;i<numberOfDevices; i++){
    // Search the wire for address
    if(sensors.getAddress(tempDeviceAddress, i)){
      // Output the device ID
      Serial.print("Temperature for device: ");
      Serial.println(i,DEC);
      // Print the data
      temp[i] = sensors.getTempC(tempDeviceAddress);
      Serial.print("Temp C: ");
      Serial.print(temp[i]);
      Serial.println();
    }
  }
  Temperature_0    ->   save(temp[0]);  //  temperatura interna del pentolone
  Temperature_1    ->   save(temp[1]);
  lcd.setCursor(0,1);
  lcd.print("t[0] ");lcd.print(temp[0],1);  lcd.print(" t[1] ");lcd.print(temp[1],1);
  lcd.setCursor(0,2);
  //   Controllo della valvola in base alle temperature
  if(comando == 0){
      if(temp[0] > soglia_max && (Valv == 1 || Valv == 0)){
          digitalWrite(pinRele,LOW);   // apre valvola
          lcd.print("Valv ");lcd.print("aperta");
          Serial.println("Valvola aperta");
          Valv = 2;
      }else if(temp[0] < soglia_min && (Valv == 2 || Valv == 0)){
          digitalWrite(pinRele,HIGH);  // chiusa
          lcd.print("Valv ");lcd.print("chiusa");
          Serial.println("Valvola chiusa");
          Valv = 1;
      }
  }
  //
  Valvola    ->   save(Valv);
  delay(Period_Ada);
}