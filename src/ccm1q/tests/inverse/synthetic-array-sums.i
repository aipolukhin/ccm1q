/* an array's element through the array's address an opt_freq temporary holds (the recorded example
   `Previous100_Grav_Rec[i] = Previous100_Grav_Rec[i + 1]`: MOVE.L #_Previous100_Grav_Rec,A5 / MOVE.L 4(A5,D7.L*4),
   0(A5,D7.L*4)), an array of a basic type and of structures alike: the sum typed the element's pointer
   (decay_operand 004899a0); a char array's index less one (the recorded example `HWD.number_buff[i - 1]`:
   -1(A5,D7.L), the index's constant the displacement unscaled)
   @expect array_sum n */
struct G { long a; short b; };
struct G *P[100];
long A[100];
struct G S[10];
char C[20];
char out, out2;
void array_sums(void)
{
    register int n;
    for ( n = 0; n < 99; ++n )
        P[n] = P[n + 1];
    for ( n = 99; n > 0; --n )
        A[n] = A[n - 1];
    for ( n = 0; n < 9; ++n )
        S[n].a = S[n + 1].a;
    for ( n = 2; n < 20; ++n )
    {
        out = C[n - 1];
        out2 = C[n - 2];
    }
}
