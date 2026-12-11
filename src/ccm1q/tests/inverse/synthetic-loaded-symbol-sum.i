/* @expect preimage_print xv xv[cnt] = GCorr1[cnt + 1]
   @expect register_home cnt
   Phase 12.2 task 12: an element read at a constant index offset with the arrays' addresses loaded into address
   registers (no free one for opt_freq's temporaries: the five register pointers): `MOVE.L #_GCorr1,A1` then
   `4(A1,D7.L*4)`.  construct_72 0040d422 folds a constant added to a symbol's address into the symbol's offset, so
   the load's line names the symbol as the parser left it and the constant is the index's (`GCorr1[cnt + 1]`, not
   `(GCorr1 + 1)[cnt]`: switch inst_loaded_symbol_constant_sum); the cast readings of the loaded address (`(int)
   GCorr1 + 4`) fold as the symbol does, inst's indexed modes taking a displacement only from the index's side
   (switch inst_loaded_symbol_reading_sum; traced: the original compiler trace the recorded example). */
extern long GCorr1[64], xv[64];
extern long save;
extern long *q3, *q4, *q5, *q6, *q7;
void f(void)
{
  register long cnt;
  register long *p3 = q3, *p4 = q4, *p5 = q5, *p6 = q6, *p7 = q7;
  for (cnt = 1; cnt < save; cnt++)
  {
    xv[cnt] = GCorr1[cnt + 1];
    *p3++ = *p4++ + *p5++ + *p6++ + *p7++;
  }
}
