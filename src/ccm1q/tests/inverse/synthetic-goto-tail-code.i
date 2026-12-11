/* an else-if chain whose first two arms end in `S = 0xA311;`, their jumps on that line: opt_tail merges the first arm's
   into the second's (the first's `P = 0;` and its jump one statement), the third arm's `if (address != 2) return;` past
   the merged block in the join reading (the recorded example; traced: the original compiler trace the copy back
   into a predecessor with code, which writes nothing the copy reads (opt_tail_goto_tails_code)
   @expect tails 1 */
char P; short S, R1, R2;
void f(unsigned char address)
{
  if (address == 3) { P = 0; S = 0xA311; } else if (address == 17) { S = 0xA311; } else {
    if (address != 2)
      return;
    S = 0xB811;
  }
  R1 = 0;
  R2 = 0;
}
