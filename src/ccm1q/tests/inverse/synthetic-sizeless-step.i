/* a pointer to a function type stepped by bytes: make_assignment normalizes `p = (code *) ((unsigned char *) p + 2)`
   into ADD_ASSIGN (print_sizeless_pointer_step; the recorded example on A1's own SDS debug records, traced:
   the original compiler trace
   @expect preimage_print p (((char *) p) + 2) */
typedef void code(void);
extern code *p;
void f(void)
{
  p = (code *) (((unsigned char *) p) + 2);
}
