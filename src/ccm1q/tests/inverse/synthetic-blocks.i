int x, y, z, a[10];
volatile int v;
int g(int k);
int h(void);
void s1(int k)
{
  k ? g(1) : h();
  (void)(k ? g(2) : h());
  x = (g(3), y);
  (g(4), h());
  a[(x = g(5), y)] = 2;
  if ( (g(6), x) )
    y = 1;
  if ( !(x = g(7)) )
    y = 2;
  if ( 1 || (x = g(8)) )
    y = 3;
  while ( (x = g(10)) != 0 )
    k = h();
  v = g(11);
  x = (v = k);
  k ? (x = 1) : (y = 2);
  x = k ? (g(12), 1) : (h(), 2);
  if ( k ? g(13) : h() )
    z = 5;
  if ( (x = 1, y = 2, z) )
    k = 6;
  for ( x = 0, y = 1; x < k; x++, y-- )
    a[x] = y;
}
int s2(int k)
{
  return (g(k), h());
}
int s3(int k)
{
  return k ? (g(1), 2) : 3;
}
int g2(int p, int q);
int s4(int k)
{
  int m = g(k);
  int arr[2] = {1, 2};
  int n = k ? g(1) : h();
  g2(k ? g(2) : h(), g(3));
  g2(g(4), k ? 5 : g(6));
  x = g2(h(), k && g(7));
  return m + n + arr[1] + g2(k ? h() : 1, g(8));
}
struct pair { int first, second, third, fourth; } pa, pb, *pp;
struct pair mkpair(int k);
int s5(int k)
{
  x = (k ? y : z) + 1;
  a[k ? 1 : 2] = 3;
  y = (k ? g(1) : h()) * 2;
  z = (x ? y : 0) + (k ? 0 : z);
  pa = k ? pa : pb;
  x = (k ? pa : pb).second;
  x = (k ? mkpair(1) : pb).third;
  y = (k ? *pp : mkpair(2)).first + 1;
  return (k ? x : y) - 1;
}
int s6(int k)
{
  int big[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  struct pair q = {1, 2, 3, 4};
  char text[8] = "abcdefg";
  return big[k] + q.third + text[k];
}
