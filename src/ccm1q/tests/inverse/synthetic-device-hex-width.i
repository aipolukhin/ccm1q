/* a narrow device register's value with its high bit set printed as its own hex at the register's width, `0xA108`
   (parse_operator's inverse, print_device_hex_width: the literal converted to the register's type folds to the same
   constant; traced: the original compiler trace not as a complement
   @expect statement_mask = 0xA108 */
void dev_store(void) { ((short *) 0xFFFC18)[0] = 0xA108; }
