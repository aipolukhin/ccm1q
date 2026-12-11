/* pushes through a pointer variable's address register 4 bytes apart (the recorded example's `int *rawpt`: rawpt[1] then
   rawpt[0], MOVE.L 4(A5),-(A7) / MOVE.L (A5),-(A7)): the text a double's halves print (inst's `$l:x4`,
   ccm_edit_displacement 0041ff4c), two arguments where the pointee has no double there, one push's halves where it has
   (split_calls_pointee_halves; the original compiler trace
   @expect halves_wrong 0
   @expect halves_checked 6 */
struct rec { int id; double value; };
extern int sprintf(char *, const char *, ...);
extern char buf[80];
extern int *source_ints(void);
extern double *source_doubles(void);
extern struct rec *source_recs(void);
extern void sink(void);
void ints(void)
{
    int *p;
    p = source_ints();
    sprintf(buf, "%d %d %d %d", p[0], p[1], p[2], p[3]);
    sink();
    sprintf(buf, "%d %d", p[0], p[1]);
}
void doubles(void)
{
    double *q;
    struct rec *r;
    q = source_doubles();
    sprintf(buf, "%f", q[0]);
    sink();
    r = source_recs();
    sprintf(buf, "%f", r->value);
}
