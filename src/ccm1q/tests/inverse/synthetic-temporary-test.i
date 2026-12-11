/* a short's low byte tested through an opt_freq temporary (the recorded example, the recorded example `PWR_Interupt & 0xFF`: TST.B 1(A4)):
   crunch narrows the AND under the condition, make_binary_folded drops the AND of all ones; the read alone tests the
   whole short (TST.W), a cast reads &PWR + 1 (no temporary)
   @expect temporary_narrow PWR PWR & 255|255 & PWR|PWR & 0xFF|0xFF & PWR */
unsigned short PWR;
int hit;
void f(void)
{
    if ( PWR & 0x1100 ) hit = 1;
    if ( PWR & 0x4400 ) hit = 2;
    if ( PWR & 0x1001 ) hit = 3;
    if ( PWR & 0xFF ) hit = 4;
    if ( PWR ) hit = 5;
}
