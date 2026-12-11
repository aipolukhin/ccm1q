/* a helper's call reads its operand's register (split_calls_helper_operand): BSR __sltod converts D0, which the reuse
   list holds as Int[3] after the store: the difference reads Int[3] in D0's place (the recorded example;
   the original compiler trace
   @expect reused_calls 1 */
double temp;
long Int[4];
long out;
void helper_operand(void)
{
    Int[3] = temp;
    out = (temp - Int[3]) * 60.0;
}
