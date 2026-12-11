/* an address inside an array variable printed as its element's `(RB + 2)` (parse_operator's inverse,
   print_symbol_array_element: construct_72 folds the scaled sum into the symbol's offset as for &RB[2] and
   ((char *) RB) + 2, one tree; traced: the original compiler trace
   @expect preimage_print RP RP = (RB + 2) */
unsigned char RB[25];
unsigned char *RP;
void a1(void) { RP = &RB[2]; }
