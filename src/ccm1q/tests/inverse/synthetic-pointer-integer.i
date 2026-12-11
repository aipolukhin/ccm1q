/* a pointer cast to an integer printed `(int) p` (parse_operator's inverse, print_pointer_integer_bare: `(int) (char *) p`
   the same tree at codexp; traced: the original compiler trace
   @expect preimage_print PI (int) PP */
unsigned short *PP;
int PI;
void b1(void) { PI = 2730 | (int) PP; }
