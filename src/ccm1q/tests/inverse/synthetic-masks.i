/* a bitwise operation's constant printed in hex (parse_operator's inverse, print_mask_hex: the literal's radix the lexer's
   alone; traced: the original compiler trace one code each), an AND's negative mask the complement of its positive
   @expect statement_mask MK MK &= ~0x8|MK ^= 0x3FF|&= 0xFF00|= 0x40 */
int MK;
void mask_and(void) { MK &= -9; }
void mask_or(void) { MK |= 64; }
void mask_and_value(void) { MK = MK & 65280; }
void mask_xor(void) { MK ^= 1023; }
