/* the recorded example's shape: the NO key's `x = 0; goto done;` (one line, the jump no mark of its own) out of the
   key wait past the YES code to the cleanup falling into the function's exit, the source's goto: no room between the
   marks for a copy of the cleanup's statements (opt_tail_fall_exit's tails of several statements need tail_copy_room,
   opt_tail_exit_room)
   @expect tails 0
*/
int k, x;
void wait(void);
void yes(int n);
void c1(int n);
void c2(int n);
void c3(int n);
void f(void)
{
    do {
        wait();
        if (k == 34) { x = 0; goto done; }
    } while (k != 32);
    yes(1);
    yes(2);
done:
    c1(1);
    c2(2);
    c3(3);
}
