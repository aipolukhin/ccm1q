/* a condition reading through an opt_freq temporary's register converted narrower (the recorded example `PWR_Interupt & 15`: MOVEQ #15,D0
   / AND.B 1(A6),D0 on the cached &PWR_Interupt): the front end's conversion, no cast (a cast folds to &PWR + 1, no temporary)
   @expect temporary_narrow PWR (PWR & 0xF|(PWR & 15|(15 & PWR|(0xF & PWR */
unsigned short PWR;
int hit;
void f(void)
{
    if ( PWR & 0x1100 ) hit = 1;
    if ( PWR & 0x4400 ) hit = 2;
    if ( PWR & 0x1001 ) hit = 3;
    if ( PWR & 15 ) hit = 4;
}
