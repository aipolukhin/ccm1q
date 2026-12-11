struct big { int a[4]; };
int proto(int x);
extern int seen;
static int kr(a, b) int a; char *b; { return a + *b; }
int proto(int x) { int unused; return x; }
struct big make(int v) { struct big r; r.a[0] = v; return r; }
void loc(void) { int i; register int r = 0; for (i = 0; i < 3; i++) r += i; seen = r; }
double dret(double d) { return d * 2.0; }
char cret(char c) { return c + 1; }
int lab(int x) { if (x) goto out; x++; out: return x; }
int frame(void) { char buf[200]; buf[0] = 1; return buf[0] + kr(1, buf); }
int huge(void) { char buf[40000]; buf[1] = 2; return buf[1]; }
static void calls(int a, int b, int c) { loc(); seen = a + b + c; }
long leaf(long a, long b) { long t = a * b; return t - a; }
int noret(int x) { if (x) return 1; }
