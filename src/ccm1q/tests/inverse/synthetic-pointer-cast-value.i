/* a pointer object read as another pointer printed as the value's cast `((struct R *) FM)` (parse_operator's inverse,
   print_pointer_cast_value: the read through its cast address `*((struct R **) &FM)` the same tree at codexp; traced:
   the original compiler trace
   @expect preimage_print LR LR = (struct R *) FM */
struct R { short a; long b; };
unsigned short *FM;
struct R *LR;
void a1(void) { LR = *((struct R **) &FM); }
