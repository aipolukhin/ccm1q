/* opt_tail 0047d3a0's merge of cases sharing a call and a void return (inv_opt_tail_generate_jumps, opt_tail_void_return):
   the tail the call's statement and the return's
   lone jump to the exit (its own statement, its own line), the other case jumping to it (the recorded example's
   `example_symbol (); return;`; traced: the original compiler trace
   @expect tails 1 */
int g, h, k;
void f3(void);
void vr(int x)
{
  switch (x) {
  case 1: g = 1;
    f3();
    return;
  case 2: g = 2;
    f3();
    return;
  case 3: h = 3; break;
  }
  k = 4;
}
