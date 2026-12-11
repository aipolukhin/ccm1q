int g, h, a[10];
int f1(int x, int y)
{
  int t, u, v;
  t = x + y;
  g = t * 2;
  u = x - 1;
  h = u;
  v = 5;
  g = v + x;
  return t;
}
int f2(int x)
{
  int t;
  t = x * 3;
  return t + 1;
}
int f3(int x)
{
  int t, u;
  t = 4;
  u = t + 2;
  a[u] = x;
  t = x;
  return a[t];
}
int f4(int x, int y)
{
  int t;
  t = (x & 7) | y;
  if ( t )
    g = t;
  return g;
}
int f5(void)
{
  int t, u;
  t = 3;
  u = 6;
  return t * u + g;
}
int f6(int x)
{
  int t;
  t = x > 3;
  if ( t )
    g = 1;
  return g;
}
int f7(int x, int y)
{
  int c;
  c = x == y;
  if ( c )
    h = 2;
  c = x < y;
  while ( c )
  {
    g = g + 1;
    c = g < 10;
  }
  return g;
}
int f8(int x)
{
  int t;
  t = !x;
  if ( t )
    return 1;
  return 0;
}
