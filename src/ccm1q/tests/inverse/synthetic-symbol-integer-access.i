/* a symbol's address cast through int and cached in a data register (the recorded example: MOVE.L
   #_FLAG,D5 / MOVE.L D5,A0 / CLR.B (A0)): the store through the integer cast (print_symbol_integer_access; traced:
   the original compiler trace
   @expect preimage_print FLAG *((unsigned char *) (long) &FLAG) = */
extern unsigned char FLAG, SEQ, BUF[4];
extern void show(void);
unsigned char viaint(void)
{
    unsigned char v;
    *(unsigned char *)(int)&FLAG = 0;
    v = *(unsigned char *)(int)&SEQ;
    if (v == 0 && BUF[0] == 56) goto ok;
    v = *(unsigned char *)(int)&SEQ;
    if (v == 1 && BUF[0] == 54) goto ok;
    v = *(unsigned char *)(int)&SEQ;
    if (v == 2 && BUF[0] == 55) { ok: v = *(unsigned char *)(int)&SEQ; *(unsigned char *)(int)&SEQ = v + 1; return *(unsigned char *)(int)&FLAG; }
    v = *(unsigned char *)(int)&SEQ;
    if (v == 3 && BUF[0] == 56) { *(unsigned char *)(int)&FLAG = 1; return *(unsigned char *)(int)&FLAG; }
    *(unsigned char *)(int)&SEQ = 0;
    show();
    return *(unsigned char *)(int)&FLAG;
}
