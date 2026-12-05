uint16_t ChecksumFletcher16(byte *data, size_t count )
{
  // https://www.luisllamas.es/en/arduino-checksum/
   uint8_t sum1 = 0;
   uint8_t sum2 = 0;
  // Serial.print(" count "); Serial.println(count);
   for(size_t index = 0; index < count; ++index )
   {
      sum1 = sum1 + (uint8_t)data[index];
      sum2 = sum2 + sum1;
   }
   return (sum2 << 8) | sum1;
}
