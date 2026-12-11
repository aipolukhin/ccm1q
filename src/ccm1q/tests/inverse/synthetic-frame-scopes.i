/* @expect frame_scopes 3
   block-scoped locals over overlapping frame homes (the recorded example's TFix / TFix_2 doubles at -8, Limit a float
   at -4 inside them; the original compiler trace allocate_frame_slot 00434378 reuses the bytes only for
   disjoint blocks; inv_opt_freq_frame_scopes gives each home's webs to its records in order, the blocks checked against
   add_location_life's notes (test_real_owners' frame_scopes_check) */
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
