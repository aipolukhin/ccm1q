/* an integer operation's constant (the recorded example `HWD.Map_Pntr[7 + *HWD.Cursor]`: MOVEQ.L #7,D0 / ADD.L (A1),D0): the
   constant the sum's int, make_binary_converted's conversion (a char constant there codexp cannot code)
   @expect constant_kind any */
int *cur;
int g;
void f(void)
{
    g = 7 + *cur;
}
