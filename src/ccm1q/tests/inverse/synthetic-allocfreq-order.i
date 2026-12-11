/* the allocator's places taken back to its order (inv_allocfreq_generate_order): data and address registers given by
   allocfreq 004030e1 to variables and opt_freq candidates of overlapping statements; any two of one class exchanged
   need a precedence the queue breaks
   @expect allocfreq_order_swaps 6 */
extern int g[64];
extern char *names[8];
extern void use(int, int, int);
extern int f(int);
int mix(int n, char *p)
{
    int i, j, s, t, u;
    char *q, *r;
    s = 0, t = 1, u = n;
    q = names[0], r = p;
    for (i = 0; i < n; ++i)
        for (j = 0; j < 8; ++j)
        {
            s += g[i] * j + *q++;
            t ^= g[j] + *r++;
            u -= s & t;
            if (u < 0) use(s, t, u);
        }
    *(short *) 0xFFFFFC00 = s;
    *(short *) 0xFFFFFC00 |= t;
    *(short *) 0xFFFFFC00 &= u;
    return f(s) + f(t) + u;
}
