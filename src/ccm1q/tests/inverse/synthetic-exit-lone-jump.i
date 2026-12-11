/* the recorded example' shape: `goto done;` (its own line) over the "full" block to the statements falling
   into the function's exit, the source's goto, the block before it falling there too: no opt_tail merge, no copy
   (opt_tail_fall_exit's tails of several statements only from a predecessor no lone jump with its own mark,
   opt_tail_lone_exit)
   @expect tails 0
*/
int n, m;
void A(void);
void B(void);
void C(void);
void D(int x);
void E(int x);
void f(void)
{
    if (n > 3) {
        A();
        if (m)
            goto full;
        B();
        goto done;
    }
full:
    C();
done:
    D(1);
    E(2);
}
