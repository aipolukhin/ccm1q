/* a read through a structure pointer at offset 0 of a type no member there has (the recorded example `ch = *(char *) pt`):
   the cast read, not the structure (print_struct_pointer_cast_read)
   @expect preimage_print ch *((signed char *) pt2)|*((char *) pt2)
*/
struct GR2 { unsigned short id; unsigned short len; float x; } *pt2;
char ch;
void f(void)
{
    ch = *(char *) pt2;
}
