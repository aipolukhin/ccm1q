/* a value stored to a device's register (a constant address) printed in hex (parse_operator's inverse,
   print_device_hex: the literal's radix the lexer's alone, the original compiler trace not as a character
   @expect statement_mask 0x7000 = 0x7B */
void dev_store(void) { *((char *) 0x7000) = 123; }
