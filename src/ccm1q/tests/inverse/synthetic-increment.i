int x, y, a[10], *ip, **ipp;
volatile int *vp;
int *volatile pv;
char c, *cp;
unsigned short us;
long l;
double d;
struct pair { int first, second; } p, *pp;
int f2(void);
void f1(int k, int *kp)
{
  x++;
  x--;
  ++x;
  --x;
  y = x++;
  y = ++x;
  y = x-- + 1;
  a[k]++;
  a[k++]++;
  ++a[f2()];
  ip++;
  (*ipp)++;
  cp--;
  c++;
  us++;
  l--;
  pp->first++;
  (*vp)++;
  pv++;
  (*kp)++;
  --*kp;
  x = +y;
  x = +c;
  d = +d;
  l = +us;
}
