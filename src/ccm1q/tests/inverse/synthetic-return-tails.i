/* @expect return_tails 1
   Phase 12.2 task 12: a return's copies merged (the recorded example's keyboard checks): opt_tail 0047d3a0 splits the
   `return 0;` copies' identical load off into a new branch point (split_tail 0047d9bd) the others are redirected to,
   fold_branches branching over the emptied then-blocks to it; at the lines the last `return 0;`'s statement reached
   by the BEQs, the error call falling into it (inv_opt_tail_return_tails; traced: the original compiler trace */
extern char kbd[4];
extern int recv(void);
extern void error_message(void);
int return_tails(void)
{
    int y, n;
    for (n = 0; n < 100; n++)
    {
        if (kbd[0] == '!') return 0;
        if (kbd[0] == '%') return 0;
        y = recv();
        if (y < 0) goto failed;
        if (y == '$') break;
    }
    return 1;
failed:
    error_message();
    return 0;
}
