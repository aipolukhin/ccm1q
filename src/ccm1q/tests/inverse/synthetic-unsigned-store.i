/* a constant stored to an unsigned char printed in the destination's range, `kb[0] = 128` (parse_operator's inverse,
   print_unsigned_store: the assignment converts the literal to the destination's type; traced:
   the original compiler trace
   @expect preimage_print kb kb[0] = 128 */
unsigned char kb[2];
void f(void) { kb[0] = 128; }
