/* a || chain into its then part `seq++`, which jumps to the return another statement falls into: the chain's tests'
   branches its own, no conditional tail's copies (opt_tail_chain_branches; the recorded example; traced:
   the original compiler trace
   @expect conds 0 */
unsigned char seq, kbd[4], F; char Gstr[40]; void M(void); int sprintf(char *, const char *, ...);
unsigned char f(void)
{
  F = 0;
  if (!seq && kbd[0] == 56 || seq == 1 && kbd[0] == 54 || seq == 2 && kbd[0] == 55)
    seq++;
  else if (seq != 3 || kbd[0] != 56) {
    seq = 0;
    sprintf(Gstr, "W");
    M();
  } else
    F = 1;
  return F;
}
