/* @expect push_operands any
   @expect register_home i
   Phase 12.2 task 12: a float product accumulated into a double through the helpers (`PEA 0(A4,D6.L)` of xv's
   element, xcoeffs' address computed into D0 and pushed, __muls into a frame temporary, __stod, __added into GC):
   the generation splitting a helper's operands may take a PEA's value as another operand's (the recorded example's
   `GC += xcoeffs[i_2] * xv[i_2]`, the PEA inside xcoeffs' index); the front end makes a push only of a call's
   argument, so no preimage may hold one under a value operation (test_real_read_kinds' push_operands). */
extern double GC;
extern float xcoeffs[33], xv[33];
extern void use(int);
void f(void)
{
  register int i;
  for (i = 0; i < 32; i++)
  {
    GC += xcoeffs[i] * xv[i];
    xv[i] = 0;
    use(i);
  }
}
