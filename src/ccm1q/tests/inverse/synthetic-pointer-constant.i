/* a nonzero constant stored to a pointer with no temporary (an immediate, MOVEQ.L #-1,D0 / MOVE.L D0,_P1 or
   MOVE.L #-1,...): the pointer's constant, the source's cast as the cached ones show (the recorded example's MOVE.W #-1,A6);
   the integer's form would join the function's equal integer constants in opt_freq's data class (the recorded example's
   `Raw_Samples != -1` beside a short's -1) (gen_pointer_operand_constant)
   @expect preimage_print P1 (int *) */
extern int *P1;
void f(void)
{
    P1 = (int *) -1;
}
