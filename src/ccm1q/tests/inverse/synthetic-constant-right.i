/* a bitwise operation's constant printed after the other operand, `TD = bcd_hex(rx) & 0x1F` (parse_operator's inverse,
   print_constant_right: make_binary_folded 0040c91a puts the constant first, the source's order lost; traced:
   the original compiler trace
   @expect statement_mask TD = bcd_hex() & 0x1F */
unsigned char bcd_hex(unsigned char); unsigned char rx; unsigned int TD;
void a(void) { TD = bcd_hex(rx) & 0x1F; }
