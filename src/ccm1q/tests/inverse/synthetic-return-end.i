/* a conditional tail whose copy ends in a return opt_tail merged first: case 2's `E (); return 1;` into case 4's, its
   `return 1` into the function's last, which `NC[2] = 8` falls into (opt_tail_return_ends; the recorded example; traced:
   the original compiler trace
   @expect conds 1 */
unsigned char NC[32]; int R; void E(void); void P(int);
unsigned char f(void)
{
  switch (NC[25] & 0xE) {
  case 2:
    P(1);
    if (R) {
      E();
      return 1;
    }
    NC[18] = 16;
    return 0;
  case 0:
    NC[18] = 16;
    break;
  case 4:
    NC[25] = 4;
    E();
    return 1;
  }
  NC[2] = 8;
  return 1;
}
