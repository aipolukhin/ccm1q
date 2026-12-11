/* @expect pending_taken_bound any */
/* Phase 12.2 task 12: an index computed in place from a constant a compare left in D1, `flash_pt[i + 1] - 2` after
   `Detect(...) == 1`, the saved data registers all variables': MOVEQ #1,D1 / CMP.L D1,D0, then MOVEQ #-2,D0 /
   ADD.L D7,D1 / ADD.L 0(A5,D1.L*4),D0 (the matcher's pending choice D1, then load's crunch reusing the constant there;
   the recorded example 78). */
extern int Detect(long);
extern long flash_pt[8];
extern long END, START;
extern void use(int, int, int, int, int);
void flash(int a, int b, int c, int d, int e)
{
    register int i, ra, rb, rc, rd, re;
    ra = a, rb = b, rc = c, rd = d, re = e;
    for (i = 0; i < 4; ++i) {
        START = flash_pt[i];
        if (Detect(flash_pt[i]) == 1)
            END = flash_pt[i + 1] - 2;
        use(ra, rb, rc, rd, re);
    }
}
