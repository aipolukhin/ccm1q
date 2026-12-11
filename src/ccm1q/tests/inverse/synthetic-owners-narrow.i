/* a pointer local fold_constants 004436fc substituted (its constant address in its uses: the local unreferenced, SDS debug records's
   D0 record, `.S 0,0x66`) in a function whose variables shift into D1 (Count): D0's web is the copy `Count--` keeps,
   `MOVE.B D1,D0`, a byte the 4-byte pointer's assignment would widen (owners_narrow_definitions), the recorded example; the
   local's web is opt_freq's temporary of its constant read through displacements, `MOVE.L #_XInfo+0xC,A3 / 3(A3)`
   (rule 10, fold_constants_local)
   @expect owners_wrong 0
   @expect owners_folded 2 */
unsigned char *NCX;
unsigned char SendX;
struct XI { unsigned int a, b, c; unsigned int UserSize; } XInfo;
void fast_fifo(unsigned char Count, unsigned char *pTxBuf)
{
    unsigned char *UserSize;
    if (SendX) {
        UserSize = (unsigned char *)&XInfo.UserSize;
        NCX[20] = UserSize[3];
        NCX[20] = UserSize[2];
        NCX[20] = UserSize[1];
        NCX[20] = UserSize[0];
        SendX = 0;
        Count -= 4;
        pTxBuf += 4;
    }
    while (Count--)
        NCX[20] = *pTxBuf++;
}
/* a local the same substitution reads through the constant in its block while it lives on past it: the assignment
   stays, a copy of the cached constant into its home (`MOVE.L A4,A5`), pt->m read 8(A4) in the block and 0x14(A5)
   after it (rule 10's copy), the recorded example's `pt = &Gdata` */
struct GR { double a, b; short c, d, e; long t; } Gd;
extern void use_d(double *);
extern void use_s(int);
extern long Start_T;
void show_data(int n)
{
    struct GR *pt;
    pt = &Gd;
    use_d(&pt->b);
    use_s(pt->c);
    use_s(pt->d);
    pt->t = Start_T;
    if (n) {
        use_d(&pt->a);
        use_s(pt->e);
    }
}
