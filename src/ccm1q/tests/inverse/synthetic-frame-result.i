/* a call's result in memory through A1 in a shared temporary-area slot (the recorded example's example_symbol
   after the blocks of TFix / TFix_2 at -8 and Limit at -4; the original compiler trace `LEA %-_998-8(A7),A1 /
   BSR _sqrt` writes fix, `LEA %-_998-4(A7),A1 / BSR _span` a frame temporary at -4 after limit's binding ended.  The
   call writes the slot (crunch 00421eaf's non-register return); read as a use, limit's web would reach the temporary's
   statement (inv_opt_freq_frame_webs: a binding more or less than add_location_life's notes)
   @expect frame_webs 2 */
extern double sqrt(double x);
extern float span(int *a, int *b);
struct fit { double sd; float err; double gravity; float limit_hits; };
extern struct fit fd;
extern double sum, ambient;
extern int n, m, ta, tb, hits;
extern float vals[32], out;
void frame_scopes(void)
{
    int i;
    {
        double fix;
        fix = sqrt(sum / (n - 1));
        fd.sd = fix;
    }
    {
        float limit;
        if (n > 3) limit = fd.sd * 4.0f; else limit = fd.sd * 6.0f;
        for (i = 0; i < n; i++)
            if (vals[i] <= limit) hits++;
    }
    {
        double fix_2;
        fix_2 = ambient * ((i * 2.4414 + -500.0) / 10.0 + -25.0);
        fix_2 /= 1000000.0;
        fd.gravity = fd.gravity + fix_2;
    }
    out = fd.err * span(&ta, &tb);
}
