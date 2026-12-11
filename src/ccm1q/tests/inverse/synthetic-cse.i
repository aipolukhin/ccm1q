int a, b, c, d, e, f;
int g[10];
void f1(void)
{
  c = a * b + d;
  e = a * b + f;
  f = a * b - c;
  d = a * b;
}
int f2(int x, int y)
{
  int s = 0;
  s += (x + y) * (x + y);
  s += (x + y) * 3;
  s += g[x + y];
  return s + (x + y);
}
void f3(int *p, int i)
{
  p[i + 1] = p[i + 1] + p[i + 2];
  p[i + 2] = p[i + 1] * p[i + 2];
  g[i + 1] = p[i + 1];
}
