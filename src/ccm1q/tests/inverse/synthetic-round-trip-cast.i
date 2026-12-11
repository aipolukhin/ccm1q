/* a conversion to the other family and back under an assignment is the source's cast (make_assignment_round_trip_cast):
   d = (long) (t * 3600.0) is __dtosl then __sltod, __sltod without EXTB.L a long operand (crunch_helper_operand_class;
   the recorded example; the original compiler trace
   @expect preimage_print d (signed int) (t|(int) (t */
double d, t;
void round_trip(void)
{
    d = (long) (t * 3600.0);
}
