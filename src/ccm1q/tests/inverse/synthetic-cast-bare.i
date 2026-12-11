/* a cast at an operand below a unary's printed without parentheses of its own, `K = (int) Move` (parse_operator's
   inverse, print_cast_bare: a cast binds as a unary operator; traced: the original compiler trace
   @expect preimage_print K K = (int) Move */
void Move(void);
int K;
void a1(void) { K = (int) Move; }
