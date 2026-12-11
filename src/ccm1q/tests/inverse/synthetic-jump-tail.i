/* opt_tail 0047d3a0's merges with no push before the tail (an assignment's): cases sharing their last statements, the
   first jumping into the second's (t1: inv_opt_tail_generate_jumps takes it back, its jump no construct's, the break
   after it the switch's); a merge with a push (t2: inv_opt_tail_generate's); an if / else join (t3: the then part's
   jump its else's, left merged); no merge (t4, t5).
   @expect tails 2 */
int g, h, k;
int f(int, int);
void t1(int x)
{
  switch (x) {
  case 1: g = 1;
    h = 5;
    break;
  case 2: g = 2;
    h = 5;
    break;
  case 3: g = 3; break;
  }
  k++;
}
void t2(int x)
{
  switch (x) {
  case 1: g = f(1, x);
    f(g, 64);
    break;
  case 2: g = f(2, x);
    f(g, 64);
    break;
  case 7: h = 0; break;
  }
  k = 0;
}
void t3(int x)
{
  if (x > 3) {
    g = x;
    h = 9;
  } else {
    g = x + 1;
    h = 9;
  }
  k = 1;
}
void t4(int x)
{
  if (x) g = 1; else h = 2;
  k = 3;
}
void t5(int x)
{
  while (x > 0) { if (x & 1) { g++; continue; } h++; if (h > 9) break; x--; }
  k = 4;
}
