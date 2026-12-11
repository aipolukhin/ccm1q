/* a conversion's round trip over a longer operand, `(long) ((t - n[3] - n[4]) * 360.0)`: __sltod of each long element,
   the helper path's operand of the class its rule's operand list took (crunch_helper_operand_class; the recorded example
   12.0, 16.0; the original compiler trace
   @expect preimage_print d (signed int) (|(int) ( */
double d, t;
long n[6];
void round_trip(void)
{
    d = (long) ((t - n[3] - n[4]) * 360.0);
}
