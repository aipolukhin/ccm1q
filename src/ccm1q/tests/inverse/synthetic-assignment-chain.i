/* chained assignments through memory (the recorded example `Xavg = Yavg = Tavg = 0`, the recorded example): remove_sides
   splits each inner assignment off, the next action reading its location again
   (and through opt_freq temporaries, the recorded example `Xbase = Ybase = 0`: the temporary's load between)
   @expect chain_splits 4 */
float Xavg, Yavg, Tavg;
struct { char a[8]; } d1, d2;
struct { char b[80]; } hg;
void f(void)
{
    Xavg = Yavg = Tavg = 0;
    d2.a[4] = d1.a[4] = hg.b[0x48];
}
float Gbase, Ybase, Xbase;
void g(void)
{
    Gbase = 0;
    Xbase = Ybase = 0;
    Gbase = Ybase; Ybase = Xbase; Xbase = Gbase;
    Gbase = Xbase; Ybase = Gbase; Xbase = Ybase;
}
