/* ifs' else parts in a switch's cases each S (); then the break, the function's end: opt_tail merges cases 4's and 5's into
   case 7's own (its then part ending in a jump, no P falling into it), their branches threaded to it; each a copy
   (opt_tail_else_tails; the recorded example's example_symbol (); traced: the original compiler trace
   @expect conds 2 */
unsigned char F, I; int T[8]; void S(void); void A(void); void B(void);
void f(int c)
{
  switch (c) {
  case 4: if (F) { T[I] = 1; I++; } else S(); break;
  case 5: if (F) { T[I] = 2; I++; } else S(); break;
  case 7: if (F) { A(); B(); } else S(); break;
  }
}
