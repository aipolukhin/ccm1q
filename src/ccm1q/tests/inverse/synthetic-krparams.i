int kr(a, b, c)
int a;
register int b;
char *c;
{
  return a + b + *c;
}
int kr2(x, y, z)
short x;
long y, *z;
{
  return x + (int)y + (int)*z;
}
int kr3(p, q)
unsigned p;
{
  return p + q;
}
int kr4(s)
struct pt { int x, y; } *s;
{
  return s->x;
}
