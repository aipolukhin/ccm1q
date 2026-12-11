/* a pointer member read as another pointer printed as the member value's cast `((struct S *) H.next)` (parse_operator's
   inverse, print_pointer_cast_member: the read through its cast address `*((struct S **) (((char *) &H) + 4))` the
   same tree at codexp; traced: the original compiler trace c1/c2)
   @expect preimage_print SP SP = (struct S *) H.next */
struct S { long a; int *next; };
struct S H;
struct S *SP;
void c1(void) { SP = *((struct S **) (((char *) &H) + 4)); }
