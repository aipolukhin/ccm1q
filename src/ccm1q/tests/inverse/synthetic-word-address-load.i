/* opt_freq's temporary of a constant in an address register, a word immediate (genblk's load MOVE.W #0xFFFFFC0D,A5,
   sign-extended whole; the recorded example's MOVE.W #-0x3F3,A4), beside a pointer variable later in the same register: the
   load's web a temporary (rule 0 with the records' count), the variable's its own (split_calls_word_address_load;
   the original compiler trace
   @expect owners_wrong 0 */
extern int *src(void);
extern void sink(int);
void cached(void)
{
    int *p;
    sink(((char *) 0xFFFFFC0D)[0]);
    sink(((char *) 0xFFFFFC0D)[0]);
    sink(((char *) 0xFFFFFC0D)[0]);
    sink(((char *) 0xFFFFFC0D)[0]);
    p = src();
    sink(p[1]);
    sink(p[2]);
    sink(*p);
}
