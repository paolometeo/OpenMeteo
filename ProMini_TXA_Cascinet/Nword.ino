/*  Converts a float number to a rounded unsigned integer (uint16_t)
*/
word Nword(float x) {
  word h;
  if(x >= 0) {
   h = word(x + 0.5); 
}
  if(x < 0){ 
  h = word(x - 0.5);
}
return h;
}
