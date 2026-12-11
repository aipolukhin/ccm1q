/* two pointers declared in one register, their webs disjoint (the recorded example's add / source in A5): the first web copies
   bytes through `MOVE.B (A5)+,(A4)+`, an auto-increment of size 1 (absorb_increment 0046922f folds `p += 1` into the
   access only when its size is the step's bytes, a multiple of the pointee's: the original compiler trace
   so its pointer is the char one though the short one is declared first (owners_pointer_step); the second web, the
   short pointer's, by the records (its accesses increments too, `MOVE.W #0x3030,(A5)+`: no displacement's for rule 3m)
   @expect owners_wrong 0 */
extern unsigned char src_buf[64], dst_buf[64];
extern unsigned short words[64];
extern void sync(void);
void steps(int n)
{
    unsigned short *wp;
    unsigned char *bp;
    unsigned char *dp;
    int i;
    bp = src_buf;
    dp = dst_buf;
    for (i = 0; i < n; i++)
        *dp++ = *bp++;
    sync();
    wp = words;
    for (i = 0; i < n; i++)
        *wp++ = 0x3030;
    sync();
}
