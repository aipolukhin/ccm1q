/* a switch's case returning (inv_statement_switch_generate, statement_switch_case_return): the dispatch's table entry
   (or compare) to the exit, no block in the body, `case 0: return;` (traced: the original compiler trace
   @expect switches sr1 1
   @expect switches sr2 1 */
int G, H;
void sr1(int x)
{
    switch (x) {
    case 0: return;
    case 1: G = 1; break;
    case 2: G = 2; break;
    case 3: G = 5; break;
    }
    H = 1;
}
void sr2(int x)
{
    switch (x) {
    case 1: G = 1; break;
    case 2: G = 2; break;
    case 0: return;
    case 3: G = 5; break;
    }
    H = 1;
}
