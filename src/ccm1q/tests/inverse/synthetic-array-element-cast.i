/* an address inside an array variable as another pointer printed as its element's address cast `((unsigned short *)
   (LH + 4))` (parse_operator's inverse, print_symbol_array_element_cast: the char pointer's ((char *) LH) + 4 the same
   tree; traced: the original compiler trace b)
   @expect preimage_print RQ RQ = (unsigned short *) (LH + 4) */
unsigned char LH[50];
unsigned short *RQ;
void b1(void) { RQ = (unsigned short *) &LH[4]; }
