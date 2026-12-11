/* an array element's narrowed read through a scaled index (gen_narrowed_element): opt_fold narrows the cast sum's
   operands, the element read at its low part (MOVE.B 3(A0),D0 after the index's LSL.L #2 and the array's address;
   the recorded example's MOVE.B 3(A6,D1.L*4),D0): the element's cast read, `(unsigned char) month_days[m - 2]`
   (the original compiler trace
   @expect preimage_print c (signed char) month_days[|(unsigned char) month_days[ */
extern int month_days[12];
extern int LEAP;
extern unsigned char m;
unsigned char c;
void narrowed_element(void)
{
    c = (unsigned char) (month_days[m - 2] + LEAP);
}
