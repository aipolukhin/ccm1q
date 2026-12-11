/* calls through opt_freq's temporary of a function's address (the recorded example's MOVE.L #_sprintf,A3 / JSR (A3)): the
   temporary's load the address's own type, no integer conversion (gen_function_address_temporary), the calls printed plain
   @expect call_print sprintf sprintf() */
extern int sprintf(char *, const char *, ...);
extern char Gstr[40];
extern int a, b, c, d;
void address_temporary(void)
{
    sprintf(Gstr, "%d", a);
    sprintf(Gstr, "%d", b);
    sprintf(Gstr, "%d", c);
    sprintf(Gstr, "%d", d);
    sprintf(Gstr, "%d %d", a, b);
}
