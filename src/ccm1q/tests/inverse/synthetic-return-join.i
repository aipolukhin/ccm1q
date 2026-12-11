/* each arm `sprintf (Gstr, ...); D (); return 1;`, the second's tests going past it to `return 0`: opt_tail merges the
   first arm's call rest, D () and the return into the second's (the recorded example; traced: the original compiler trace
   return_join.c): the block past its label taken back (opt_tail_block_gotos), with the return (opt_tail_value_return)
   @expect tails 1
   @expect blocks 1 */
int l; char dir[4]; char Gstr[40]; void D(void); int sprintf(char *, const char *, ...);
int f(void)
{
  if (l == 0 && (dir[l] == 'N' || dir[l] == 'S')) {
    sprintf(Gstr, "EW");
    D();
    return 1;
  }
  if (l == 1 && (dir[l] == 'E' || dir[l] == 'W')) {
    sprintf(Gstr, "NS");
    D();
    return 1;
  }
  return 0;
}
