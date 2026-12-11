/* an indexed double pushed through a register opt_freq loaded with the array's address (the recorded example
   `sprintf(string, ..., locations_num_param[strl_5])`: MOVE.L 4(A6,D7.L*8),-(A7) / MOVE.L 0(A6,D7.L*8),-(A7)), and two
   members of an 8-byte structure pushed as two arguments through the same shape of address; a double local stored by
   its two halves (the recorded example `Options_dbl[id] = num`: MOVE.L %-_998-8(A7),(A0) / MOVE.L %-_998-4(A7),4(A0))
   @expect halves_wrong 0
   @expect halves_checked 7 */
extern int sprintf();
extern double atof();
extern char string[40];
double vals[10];
struct two { long a, b; } pairs[10];
void indexed_halves(int i, int j)
{
  sprintf(string, "%f", vals[i]);
  sprintf(string, "%f", vals[j]);
  sprintf(string, "%f %f", vals[i], vals[j]);
  sprintf(string, "%ld %ld", pairs[i].a, pairs[i].b);
  sprintf(string, "%ld %ld", pairs[j].a, pairs[j].b);
}
double dvals[10];
void frame_halves(int i, char *s)
{
  double num;
  num = atof(s);
  dvals[i] = num;
}
