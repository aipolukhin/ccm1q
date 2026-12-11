/* opt_tail 0047d3a0's merge of cases sharing a call and a statement ending in a void return (its code then the jump to
   the exit on one line, no value loaded: inv_opt_tail_generate's block end, opt_tail_void_return_statement;
   the recorded example's `HWD.Index++; return;`; traced: the original compiler trace
   @expect tails 1 */
int g, h, k;
void f3(void);
void vs(int x)
{
  switch (x) {
  case 1: g = 1;
    f3();
    k++; return;
  case 2: g = 2;
    f3();
    k++; return;
  case 3: h = 3; break;
  }
  k = 4;
}
