/* an asm function's unreferenced block-scoped local (the recorded example's `i`s in D7 where `w` is dead): opt_freq 00401cb0
   at 107-123 gives it alloc_reg_scope 00403013's register, the first rule allocate_rule_register 004340d0 finds free over
   its block's statements (D7 here; at function scope D6); traced: the original compiler trace
   @expect owners_scope_block 1 */
extern int sig(void);
extern void f1(void);
extern void f2(int);
void with_block(void)
{
    int w;
    w = sig();
    L1: if (sig() & 64) goto L2;
    w += 1;
    if (w < 1000) goto L1;
    L2: asm(" NOP");
    {
        int i;
        f1();
        f2(5);
    }
}
