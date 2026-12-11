int x, y, z, *ip, a[10];
char c, *cp;
long l;
struct big { int w[8]; } sb, sc, *bp;
struct big mkbig(void);
struct big mkbig2(int k, struct big b);
int g(int k);
int h(void);
int g2(int k, int m);
int *pp(void);
void s1(int k)
{
  if ( (x = g(k)) != 0 )
    y = 1;
  if ( g(h()) )
    y = 2;
  if ( (x = y = k) )
    z = 3;
  if ( x ? (y = 1) : (z = 2) )
    k = 4;
  if ( (x = 1, y) )
    z = 5;
  if ( !(x = g(k)) )
    z = 6;
  if ( k && (x = g(k)) )
    z = 7;
  if ( k || (x = g(k)) )
    z = 8;
  if ( (long)(x = g(k)) )
    y = 9;
  if ( (char *)(ip = pp()) )
    y = 10;
  switch ( x = g(k) )
  {
  case 1:
    y = 1;
    break;
  default:
    y = 2;
  }
  *ip = (x = k);
  a[x = k] = 3;
  x = (y = g(k)) + (z = h());
  sb = mkbig();
  x = mkbig().w[2];
  x = (c = k);
  y = (x = k) ? 1 : 2;
  z = k ? g(1) : h();
  g((x = k, y));
  g2(x = k, y = h());
  cp = (char *)(ip = pp());
  *pp() = g(k);
  sc = mkbig2(g(k), sb);
  bp->w[g(k)] = h();
  l = (x = g(k));
  x = k ? (y = g(1)) : (z = h());
  z = (x = g(k), y = h(), x + y);
}
int s2(int k)
{
  return x = g(k);
}
int s3(int k)
{
  return k ? (x = 1) : (y = 2);
}
int s4(int k)
{
  return (x = k, g(x));
}
struct big s5(void)
{
  return mkbig();
}
int s6(int k)
{
  return g(k) + h();
}
int s7(int *p)
{
  return *p = g(*p);
}
int s8(int k)
{
  return a[k] = (x = g(k));
}
int s9(int k)
{
  return !(x = g(k));
}
char s10(int k)
{
  return c = g(k);
}
int s11(int k)
{
  return (y = k) ? g(1) : (z = h());
}
int s12(int k)
{
  while ( (x = g(k)) > 0 )
    k = h();
  for ( y = 0; (z = g(y)) < k; y = h() )
    a[y] = z;
  do
    k = g(k);
  while ( (x = h()) != 0 );
  return k;
}
