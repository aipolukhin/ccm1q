/* an operand spilled across a call (the recorded example `avg_A = (avg_A + example_symbol(0)) >> 1`):
   crunch's ccm_spill_all_temporaries 004211db stores the operand crunched first, busy in D0, to a frame slot before the
   call, the sum reading the slot (crunch_call_spill)
   @expect spilled_operand any */
extern long avg(long);
long *p;
long q;
void f2(void)
{
    *p = (*p + avg(0L)) >> 1;
}
void f3(void)
{
    q = (q + avg(1L)) >> 1;
}
