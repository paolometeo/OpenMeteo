/*  Trasforma un numero float    in un 
    numero intero arrotondato
    -10.3  >> -10
    -10.8  >> -11
*/
int nint(float x) {
  int h;
  if(x >= 0) {
   h = int(x + 0.5); 
}
  if(x < 0){ 
  h = int(x - 0.5);
}
return h;
}
