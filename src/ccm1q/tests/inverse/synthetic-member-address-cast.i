/* an address inside a structure variable stored to another pointer printed as the member's address cast,
   `UP = (unsigned char *) &EX.u` (parse_operator's inverse, print_symbol_member_address_cast: the char pointer's sum
   `((char *) &EX) + 8` the same tree; traced: the original compiler trace c)
   @expect preimage_print UP UP = (unsigned char *) &EX.u */
struct E { char *p; unsigned int a; unsigned int u; };
struct E EX;
unsigned char *UP;
void c1(void) { UP = (unsigned char *) &EX.u; }
