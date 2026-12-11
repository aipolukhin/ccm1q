/* a sum with a negated right operand printed as the source's difference `X = 32 - N` (parse_operator's inverse,
   print_negate_difference: construct_73 builds `a - b` as the sum of a and -b; traced: the original compiler trace
   @expect preimage_print X X = 32 - N */
int N, X;
void a1(void) { X = 32 - N; }
