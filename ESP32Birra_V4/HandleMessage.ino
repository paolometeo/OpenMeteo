/////////////////////////////////////////////////////////////////////
// this function is called whenever an 'relay' feed message
// is received from Adafruit IO. it was attached to
// the 'relay' feed in the setup() function above.
void handleMessage(AdafruitIO_Data *data) {

  // convert the data to integer
  int reading = data->toInt();
  Serial.println();
  Serial.print("received <- ");
  Serial.println(reading);
  Serial.println();
  comando = reading;
  telecomando(comando);
 }