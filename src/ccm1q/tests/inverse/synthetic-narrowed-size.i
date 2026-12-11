/* a narrowing cast's operand narrowed to the other signedness of its width printed bare, and a short constant below
   zero as the difference, `X = (unsigned short) (Opt[1] - 2)` (parse_operator's inverse, print_narrowed_operands_size,
   print_negative_sum_narrow: the same low bits, one code; traced: the original compiler trace b)
   @expect preimage_print X X = (unsigned short) (Opt[1] - 2) */
int Opt[4]; int X;
void b1(void) { X = (unsigned short) ((short) Opt[1] - 2); }
