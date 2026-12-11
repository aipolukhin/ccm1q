/* a merge at an if / else's join whose arms' join lies past the tail: the arms end in the same call, the else arm an if
   of its own skipping past the call (the recorded example's `example_symbol (4, 104, Gstr, Font10x8, 1)`; traced:
   the original compiler trace inv_opt_tail_generate_jumps takes the tail back into the then arm's jump and the
   else's fall (opt_tail_join_tails).
   The then arm's jump goes to the arms' join after the emptied tail (opt_tail_thread_falls).
   @expect tails 1
   @expect dangling 0
   The emptied tail's place the join it fell into (the core's CTHREAD row).
   @expect threads 1 */
int P, B1, B2; char Gstr[40];
int sprintf(char *, const char *, ...); void G(int, int, char *, int);
void f(void)
{
  if (P & 4) {
    sprintf(Gstr, "Charging %d", B1);
    G(4, 104, Gstr, 1);
  } else if (P & 8) {
    sprintf(Gstr, "FULL");
    G(4, 104, Gstr, 1);
  }
  if (P & 0x40) B2 = 1;
}
