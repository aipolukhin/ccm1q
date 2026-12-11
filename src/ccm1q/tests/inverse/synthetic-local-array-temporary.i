/* local arrays initialized from constants whose addresses opt_freq caches in address registers (the recorded example's HDash,
   HDDash): the block copy's destination copied from the temporary, `MOVE.L A3,A0` after `LEA %-_998-0x1C(A7),A3`
   (initializer_temporary_address; the original compiler trace */
extern void line(char *a, char *b, int x);
void dashes(int n)
{
    char ha[7] = { 0, 16, 16, 16, 0, 0, 0 };
    char hb[7] = { 0, 16, 16, 16, 16, 16, 0 };
    int i;
    for (i = 0; i < n; ++i) {
        line(ha, hb, i);
        line(hb, ha, i + 1);
        line(ha, ha, i + 2);
        line(hb, hb, i + 3);
    }
}
