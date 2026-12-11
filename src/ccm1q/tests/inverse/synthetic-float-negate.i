/* a floating product negated and added: the product in a temporary slot (__muld), the negation EORI.W #0x8000 on its
   high word (inst 0044db64's op 28 rule), __addd (the recorded example 31.2 DCI = -(cos(DOLN) * k1) + k2;
   the original compiler trace
   @expect preimage_print s -(a * 0.5) + 0.25 */
double a, s;
void negate_global(void)
{
    s = -(a * 0.5) + 0.25;
}
