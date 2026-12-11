/* a register variable assigned a floating expression's conversion: __dtoul's helper path the assignment's operand,
   D0 then MOVE.B D0,D7 (crunch_helper_register_view; the recorded example 30.0; the original compiler trace
   @expect helper_register_view any */
double V, Mi, Ma;
extern void put(int);
void meter(void)
{
    register unsigned char Pbar;
    Pbar = (V - Mi) * 100.0 / ((Ma - Mi) * 5.0);
    put(Pbar);
    put(Pbar + 1);
}
