/* a constant opt_freq caches in an address register, compared with and stored to pointers (the recorded example's
   `Survey_Pntr->Next_Survey == (int *) -1`, MOVE.W #-1,A6 / CMP.L A6,D0; `HSurvey.Next_Survey = (int *) -1`, MOVE.L
   A6,...): alloc_expression gives the cached constant its type's class, so it was the pointer's, the source's cast
   (gen_temporary_pointer_operand; `-1` an int's, MOVEQ.L #-1,D7: the original compiler trace
   @expect preimage_print P1 (int *) */
extern int *P1, *P2, *P3, *Q;
void f(void)
{
    if (Q == (int *) -1) goto L1;
    P1 = (int *) -1;
    P2 = (int *) -1;
    P3 = (int *) -1;
    L1: ;
}
