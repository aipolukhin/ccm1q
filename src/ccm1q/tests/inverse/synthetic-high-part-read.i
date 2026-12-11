/* a short's high byte tested through its cast address (the recorded example `*((signed char *) &PWR_Interupt) & 4`: BTST #2,(A6) on the
   cached &PWR_Interupt); the name alone would read the whole short
   @expect high_part_read PWR *((signed char *) &PWR)|*((char *) &PWR)|*((unsigned char *) &PWR) */
unsigned short PWR;
int hit;
void f(void)
{
    if ( *(signed char *)&PWR & 4 )
        hit = 1;
}
