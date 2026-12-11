/* an indexed double pushed through a register opt_freq loaded with the array's address (the recorded example's loops:
   MOVE.L 4(A6,D7.L*8),-(A7) / MOVE.L 0(A6,D7.L*8),-(A7)), read before the core's homes exist too (its prepass:
   inv_crunch_conditional_arms' one_value_arm on a pair's arms): nothing known of the register's object then, so the
   halves stay one push, as pointee_double's unknown (eight_byte_register_object -1; switch
   split_calls_indexed_halves_unknown)
   @expect halves_wrong 0
   @expect halves_checked 4
   @expect halves_unknown any */
extern int sprintf();
extern char string[40];
double vals[10];
void indexed_halves(int i, int j)
{
  sprintf(string, "%f", vals[i]);
  sprintf(string, "%f", vals[j]);
  sprintf(string, "%f %f", vals[i], vals[j]);
}
