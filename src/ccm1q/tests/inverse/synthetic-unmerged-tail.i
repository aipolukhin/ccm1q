/* the pairs no release tells apart (lossy_rules.md, opt_tail 0047d3a0; trace analysis/phase12/traces/unmerged-tail-v1.txt):
   tail_join is the recorded example's shape, the if / else of two sprintf calls (one format) opt_tail merges at a join holding a
   variable's definition; tail_argument a conditional argument alike (the same code).  Each pair of the two is read as
   if / else for want of a release; the lossy reading makes them expressions.
   @expect unmerged_tails 2 */
extern int sprintf();
extern int strlen();
extern void show();
char T[40], G[40], *Fmt;
float fy, fx;
int r, c;
void tail_join(void)
{
    int n;
    n = strlen(T);
    show(r - n, 1, T, c);
    switch (c) { case 0: goto a; case 1: goto b; default: goto e; }
a:  if (fy <= 0.0f) goto m;
    sprintf(G, Fmt, fy);
    goto j;
m:  sprintf(G, Fmt, fy * -1.0f);
j:  n = strlen(G);
    show(r - n, 2, G, c);
    sprintf(T, "%f", fx > 0.0f ? fx : fx * -1.0f);
b:  n = strlen(T);
    show(r - n, 3, T, c);
e:  show(r, 4, T, c);
}
void tail_argument(void)
{
    int n;
    n = strlen(T);
    show(r - n, 1, T, c);
    switch (c) { case 0: goto a; case 1: goto b; default: goto e; }
a:  sprintf(G, Fmt, fy > 0.0f ? fy : fy * -1.0f);
    n = strlen(G);
    show(r - n, 2, G, c);
    sprintf(T, "%f", fx > 0.0f ? fx : fx * -1.0f);
b:  n = strlen(T);
    show(r - n, 3, T, c);
e:  show(r, 4, T, c);
}
