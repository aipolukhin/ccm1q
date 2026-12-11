/* an incomplete structure's pointer plus bytes (no definition in the unit, with a word load at offset 6): no arithmetic on an incomplete type in C90, the
   bytes through a char pointer cast back (parse_operator_incomplete_bytes)
   @expect preimage_print q *((short *) (((char *) p) + 6)) */
struct H;
extern struct H *p;
extern short q;
void f(void)
{
    q = *((short *) ((char *) p + 6));
}
