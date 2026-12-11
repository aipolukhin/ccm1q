/* an asm function whose register holds a variable's two webs beside two unreferenced block-scoped locals
   (the recorded example's D7: w's counter and second loop, two `i`s alloc_reg_scope 00403013 gives D7): three records, two
   webs; rule 5 (the records owing webs) takes the second web from the first's owner, two candidates left, and the
   reading RECORDS_OPEN (a record may own no web) is asked; traced: the original compiler trace
   @expect owners_records_open_asked 1 */
extern int sig(void);
extern void f1(void);
extern void f2(int);
extern unsigned char buf[60];
void cover_asked(void)
{
    int w;
    {
        int j;
        f1();
        asm(" NOP");
    }
    w = 0;
    L1: if (sig() & 64) goto L2;
    w += 1;
    if (w < 1000) goto L1;
    L2: f2(3);
    w = 0;
    L3: buf[w] = sig();
    w += 1;
    if (w <= 50) goto L3;
    {
        int k;
        f1();
        f2(5);
    }
}
