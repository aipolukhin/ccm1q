/* a read through a pointer to a function type (Ghidra's `code *`): make_indirection reads the pointee, so the source
   cast the pointer to the read's type (print_sizeless_pointer_read; the recorded example on A1's own SDS debug records, traced:
   the original compiler trace
   @expect preimage_print SUM *((short *) p) */
typedef void code(void);
extern short SUM;
extern code *p;
void f(void)
{
  SUM = *((short *) p) + SUM;
}
