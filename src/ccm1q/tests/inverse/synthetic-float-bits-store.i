/* an integer's bits stored into a float global (`*((long *) &f) = L`, MOVE.L _L,_f): the left side keeps the integer
   read's kind, the source's cast lvalue; the declaration's float would convert the value (make_assignment_bits_lvalue)
   @expect preimage_print f *((signed int *) &f) = L|*((int *) &f) = L|*((long *) &f) = L|*((signed long *) &f) = L */
extern float f;
extern long L;
void store_bits(void)
{
    *((long *) &f) = L;
}
