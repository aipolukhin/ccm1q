/* a constant opt_freq caches in an address register (stored to pointers, MOVE.W #-1,A5) compared with an integer
   variable: alloc_expression gave it its pointer type's class, so the comparison was of pointers, the integer
   converted (the recorded example's `(int *) id_count != (int *) -1`, CMP.L A6,D7; gen_temporary_pointer_integer;
   the original compiler trace
   @expect temporary_compare (int *) N|(int *) 0xffffffffu */
struct R { int *next; int *first; int *last; };
extern struct R *rp;
extern int N;
extern void hit(int);
void g(void)
{
    if (rp->next == (int *) -1) hit(1);
    if (rp->first == (int *) -1) hit(2);
    if (rp->last == (int *) -1) hit(3);
    if ((int *) N != (int *) -1) hit(4);
}
