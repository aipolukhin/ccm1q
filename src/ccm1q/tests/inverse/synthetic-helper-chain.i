/* an assignment's value assigned where the inner assignment's value is an internal function's (the recorded example's
   CAL.XANGLE_SENS = XANGLE_SENS = 30.0 / x3; the original compiler trace remove_sides splits g = 30.0 / x
   off, __divd writes g through its last pushed address, then cal.s = g moves g's halves (split_calls_helper_chain);
   direct's helper writes cal.s itself, one action
   @expect chain_splits 2 */
struct cal { int a; double s; float t; };
extern struct cal cal;
extern double g;
extern float f;
void chained(int x)
{
    cal.s = g = 30.0 / x;
    cal.t = f = 2.0f / x;
}
void direct(int x)
{
    cal.s = 30.0 / x;
    cal.t = 2.0f / x;
}
