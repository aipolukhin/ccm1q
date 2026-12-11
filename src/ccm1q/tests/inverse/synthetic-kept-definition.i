/* a register variable's definition whose value only the block exit's test reads, kept by the code (fold_complex's
   `if (!(b = *p))`; the recorded example on A1's own SDS debug records: MOVE.L D6,A0 / MOVE.B (A0),D7 / BNE):
   sole_definition_reference 004451a0 gives a plain read's definition to the use's fold (TST.B 0x206F3C, the variable
   gone), so the kept one reads volatile (sole_definition_kept_volatile; traced: the original compiler trace
   @expect kept_definition D7
   @expect register_home b
   @expect kept_print b b = ((volatile signed char *) 0x206F3C)[0] */
extern unsigned char Q;
unsigned char v(void)
{
  unsigned char b;
  b = *((volatile unsigned char *) 0x206f3cu);
  if (!b) Q = 1;
  b = *((volatile unsigned char *) 0x206f3cu);
  if (b == 3) Q = 2;
  return 0;
}
