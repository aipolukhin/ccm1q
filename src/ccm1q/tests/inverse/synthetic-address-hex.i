/* a constant address printed as an int literal in upper case hex, `((short *) 0xF0000)` (parse_operator's inverse,
   print_address_hex: the unsigned literal's tree; traced: the original compiler trace
   @expect statement_mask (short *) 0xF0000) */
void a2(void) { ((short *) 0xF0000)[0] = 1; }
