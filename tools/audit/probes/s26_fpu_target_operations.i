extern void take_float(float);
extern void take_double(double);
extern float gf;
extern double gd;
extern long double gl;
extern signed char gc;
extern short gs;
extern long gi;
extern unsigned long gu;
extern unsigned char guc;
extern unsigned short gus;
void constants(void) { gf = 0.0f; gd = 1.0; gl = 0.0L; gf = 1.0f; gd = 0.0; gl = 1.0L; gf = 2.5f; gd = 1e300; }
void arithmetic(float *p, double *q, long double *r)
{
    *p = *p + 1.5f; *p = *p - 2.5f; *p = *p * 3.5f; *p = *p / 4.5f;
    *q = *q + *p; *q = *q - 2.0; *q = *q * *q; *q = *q / 3.0;
    *r = *r + *q; *r = *r * 2.0L; *r = -*r; *q = -*q; *p = -*p;
    take_float(*p); take_double(*q); take_double(*p);
}
int compare(float x, double y, long double z) { return (x < 1.5f) + (y >= 2.0) + (z != 0.0L) + (x == y) + !x + (y ? 1 : 0); }
void conversions(float f, double d, long double l)
{
    gc = f; gs = d; gi = l; gu = d; guc = f; gus = l;
    gf = gc; gd = gs; gl = gi; gd = gu; gf = guc; gl = gus;
    gf = d; gd = f; gl = f; gf = l; gd = l; gl = d;
}
