/* the recorded example's shape: an if / else in a loop, a goto out of the else's head, the then arm's jump over the
   else a statement of its own (its mark's line), the join's block falling into the loop's step: no merge of opt_tail's
   (test_real_opt_tail: the then arm's lone jump with its own mark no merge's redirect, no tail: opt_tail_lone_jump)
   @expect tails 0 */
double GC, Gav1, Gav2, Box[40], S, T, Sum;
int cnt, save, Navg1, flag, Box_Len;
void f(void)
{
    for (cnt = 1; cnt < save + 1; cnt++) {
        GC = Box[cnt];
        if (!flag) {
            Gav1 = (Gav1 * (cnt - 1) + GC) / cnt;
        } else {
            if (cnt > Box_Len) goto avg;
            Gav1 = (Gav1 * (cnt - 1) + GC) / cnt;
            Box[cnt] = GC;
        }
        S = Gav1;
        goto join;
    avg:
        Navg1++;
        Gav1 = (Gav1 * Box_Len - Box[Navg1] + GC) / Box_Len;
        Box[Navg1] = GC;
        S = Gav2;
        GC = Gav1;
    join:
        T = GC - S;
        Sum += T * T;
    }
}
