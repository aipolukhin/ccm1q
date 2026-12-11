/* a switch ending the function with a default case (inv_statement_switch_generate, statement_switch_return_end): its
   breaks the jumps to the exit, its end the exit (traced: the original compiler trace the recorded example)
   @expect switches rl 1
   @expect switches rm 1 */
double T;
double A[8];
void rl(unsigned char x)
{
    switch (x) {
    default: A[0] = T; break;
    case 1: case 3: A[1] = T; break;
    case 4: A[3] = T; break;
    case 6: A[6] = T; break;
    case 7: A[7] = T; break;
    }
}
void rm(unsigned char x)
{
    switch (x) {
    case 1: case 3: A[1] = T; break;
    case 4: A[3] = T; break;
    case 6: A[6] = T; break;
    default: A[0] = T; break;
    case 7: A[7] = T; break;
    }
}
