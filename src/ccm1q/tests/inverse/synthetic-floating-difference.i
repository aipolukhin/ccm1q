/* a floating difference prints as one (print_floating_difference): ccm1q_construct_73 0040ed6a builds `temp - I` as
   construct_72(temp, make_negate((double) I)), so the sum of the negation prints `temp - I`, not `temp + (-I)` (which
   negates the long before converting it; the recorded example; the original compiler trace
   @expect preimage_print out temp - I */
double temp;
long I;
long out;
void difference(void)
{
    out = (temp - I) * 60.0;
}
