/* a switch closing a for (;;)'s body (inv_statement_switch_generate, statement_switch_loop_end): each break the loop's back
   jump, threaded to its head (opt_fold's mask 0x200), no
   block of its end; a case leaving the loop a goto past it (the recorded example); the original compiler trace
   @expect switches ls 1 */
int G, H;
unsigned short *P;
void ls(void)
{
    int id;
    for (;;) {
        id = *P;
        switch (id) {
        case 4104: G = 1; P += 2; break;
        case 4100: G = 2; P += 3; break;
        case 65535: goto done;
        case 1: G = 3; P += 5; break;
        }
    }
done:
    H = 1;
}
