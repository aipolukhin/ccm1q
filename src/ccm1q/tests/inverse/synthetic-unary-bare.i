/* a unary minus at an operand below a unary's printed without parentheses of its own, `UN = -UM` (parse_operator's
   inverse, print_unary_bare; traced: the original compiler trace f)
   @expect preimage_print UN UN = -UM */
int UM, UN;
void f1(void) { UN = -UM; }
