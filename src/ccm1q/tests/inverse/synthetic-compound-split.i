/* crunch 00421eaf's split of a compound assignment whose left is reused (551-572, crunch_split_compound): `t->tot -=
   86400000` with t->tot's value in D0 is SUB.L D7,D0 / MOVE.L D0,(A1) (D7 opt_freq's constant); the generation's
   preimage the SUB_ASSIGN (53) itself (the recorded example, the original compiler trace
   @expect reused_root 53 */
struct T { int tot; };
void f(struct T *t, int sec)
{
    if (sec < 0) goto neg;
    t->tot += 1000 * sec;
    if (t->tot < 86400000) goto out;
    t->tot -= 86400000;
    goto out;
neg:
    t->tot += 1000 * sec;
    if (t->tot >= 0) goto out;
    t->tot += 86400000;
out: ;
}
