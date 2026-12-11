/* opt_tail 0047d3a0's merge of cases sharing their last statement at the function's end, the switch's breaks the exit's
   (inv_opt_tail_generate_jumps, opt_tail_exit_tails): the tail falls into the exit, the other cases jump to it, no
   construct's jump (the recorded example's example_symbol (); traced: the original compiler trace
   @expect tails 1 */
int g, h, k;
void f1(void);
void f2(void);
void f3(void);
void x2(int x)
{
  switch (x) {
  case 1: f1(); break;
  case 2: f2(); break;
  case 50: g = 1; f3(); break;
  case 51: g = 2; f3(); break;
  case 55: g = 3; f3(); break;
  }
}
