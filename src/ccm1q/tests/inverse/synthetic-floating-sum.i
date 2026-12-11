/* a floating difference in the front end's form (the recorded example's `yyend = 72.0 - data * 60.0`): ccm1q_construct_73's
   ADD of the negation, make_binary_folded's constant second, __subd(72.0, the product) (gen_floating_sum_form; the SUB
   form runs otherwise in the core's ADVANCE, the literal materialized: the original compiler trace
   @expect preimage_print yyend -(_t_1 * 60.0) + */
extern double *src;
extern short yyend;
void floating_difference(void)
{
    double data;
    data = *src;
    yyend = 72.0 - data * 60.0;
}
