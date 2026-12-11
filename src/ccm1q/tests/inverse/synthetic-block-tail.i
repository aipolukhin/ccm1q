/* opt_tail 0047d3a0's tail as the whole block split_tail 0047d9bd made: the cases' last argument pushes differ, the
   call, the next line and the break are one tail (three statements by SDS debug records's line marks), the first case jumping
   into the second's (b1); a tail of one statement (b2).  inv_opt_tail_generate's tail_end covers the block, one tail
   in one round (without opt_tail_block the rounds take the call's statement, then the rest past it emptied: three).
   @expect blocks 1
   @expect tails 2 */
int g, h, k;
int f(int, int);
void b1(int x)
{
  switch (x) {
  case 1: h = x;
    g = f(1, h);
    k = 7;
    break;
  case 2: h = x + 1;
    g = f(2, h);
    k = 7;
    break;
  case 5: g = 0; break;
  }
  h = 0;
}
void b2(int x)
{
  if (x > 3)
    f(x, 5);
  else
    f(x + 1, 5);
  g = 1;
}
