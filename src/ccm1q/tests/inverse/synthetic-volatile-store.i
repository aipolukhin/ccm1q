/* a store of 0 through a volatile object whose address opt_freq cached in a data register (the recorded example
   on A1's own SDS debug records: MOVE.L #0x21BE90,D5 / MOVE.L D5,A0 / MOVE.B #0,(A0)): rule mode 1's MOVE.B #0, mode 0 would print
   CLR.B (A0) (inst_first_fit_loaded; traced: the original compiler trace
   @expect preimage_print FLAG *((volatile unsigned char *) (long) &FLAG) = 0 */
extern unsigned char FLAG, SEQ;
unsigned char f(void)
{
    *(volatile unsigned char *)(int)&FLAG = 0;
    if (SEQ == 3) SEQ = *(unsigned char *)(int)&FLAG;
    return *(unsigned char *)(int)&FLAG;
}
