/* a byte variable's bit test (BTST #6,D1 reads bit 6, the .B part) and a short variable in the same register: the
   short's word write in the outer loop does not reach the byte's test, two webs, two owners (owners_bit_test_part;
   the recorded example on A1's own SDS debug records; traced: the original compiler trace
   @expect owners_wrong 0 */
void f(void)
{
  unsigned char b;
  short s;
  do
  {
    do
      b = *((volatile unsigned char *) 0xfffffc0du);
    while ((b & 0x40) == 0);
    s = *((volatile unsigned short *) 0xfffffc0eu);
  }
  while (s != 6);
  *((volatile unsigned short *) 0xfffffc0eu) = 0x11;
}
