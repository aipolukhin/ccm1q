/* the declared locals' sum, not the frame's allocation, chooses dofunc's frame mode (dofunc_declared_frame_mode;
   the recorded example; the original compiler trace
   @expect declared_frame_modes 1 */
extern void put(char *, int);
void meter(int n, int k)
{
    int i;
    char Bstr[21];
    if (k) {
        short a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12;
        char s1[24];
        a1 = a2 = a3 = a4 = a5 = a6 = a7 = a8 = a9 = a10 = a11 = a12 = (short) n;
        put(s1, a1 + a2 + a3 + a4 + a5 + a6 + a7 + a8 + a9 + a10 + a11 + a12);
    } else {
        short b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12;
        char s2[24];
        b1 = b2 = b3 = b4 = b5 = b6 = b7 = b8 = b9 = b10 = b11 = b12 = (short) k;
        put(s2, b1 + b2 + b3 + b4 + b5 + b6 + b7 + b8 + b9 + b10 + b11 + b12);
    }
    for (i = 0; i < n; ++i)
        Bstr[i] = 0;
    put(Bstr, i);
}
