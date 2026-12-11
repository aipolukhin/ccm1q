/* a chain of double assignments: remove_sides splits each inner assignment off, the variable's two stores one inst
   call, each copy of the previous variable's halves an action (split_calls_chain_halves; the recorded example 307;
   the original compiler trace
   @expect chain_splits 6 */
double d1, d2, d3, d4, d5;
extern void use(double *, double *, double *, double *, double *);
void chain(void)
{
    double v1, v2, v3, v4, v5;
    d5 = d4 = d3 = d2 = d1 = 0.0;
    v5 = v4 = v3 = v2 = v1 = 0.0;
    use(&v1, &v2, &v3, &v4, &v5);
}
