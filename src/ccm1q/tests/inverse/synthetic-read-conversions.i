/* a long array element converted to double through __sltod (the recorded example `(int) (double) Options_Int[i / 9]`:
   MOVE.L (_Options_Int,A0),D0 / PEA / BSR __sltod): no narrower integer conversion over the full read
   @expect read_conversion any */
long Options_Int[20];
unsigned char gi;
double dv;
void a(void)
{
    dv = (double) Options_Int[gi / 9];
}
