int a, b, c, *p, arr[10], i;
long l;
char ch;
unsigned char uc;
short sh;
double d, e;
float fl;
struct s { int x; int y; } st, *ps;
int g(int k);
int h(void);
double dg(double v);
struct s ms(void);
void s1(int k)
{
  a = k ? b : c;
  a = k > 0 ? b + 1 : c * 2;
  a = (b, c);
  a = (g(1), g(2));
  a = b < c;
  a = b == c && k;
  a = !k;
  a = k || b;
  if ( k ? b : c )
    a = 1;
  if ( (k && b) ? c : a )
    a = 2;
  d = 1.5;
  e = d * 2.5;
  fl = 3.25f;
  d = dg(0.5);
  a = (int)(char)k;
  l = (long)k;
  p = &arr[k];
  a = *p ? 1 : 0;
  a = g(k) ? g(1) : g(2);
  ps->x = k ? 3 : 4;
  st.y = k > 1 ? (b > c ? b : c) : a;
  k ? g(1) : g(2);
  a = (a & 0xff) == 3;
  a = (b & 3) != 0;
  if ( (k & 0x10) == 0x10 )
    a = 3;
  if ( (uc & 0x0f) == 5 )
    a = 4;
  if ( (sh & 0xff) != 0 )
    a = 5;
  a = b - (-c);
  a = b + -c;
  a ^= k;
  a <<= 2;
  ch = k;
  a = ch;
  st = ms();
  a = ms().x;
  a = k ? (b, c) : (c, b);
  a = (k ? b : c) + (k ? c : b);
  a = (a = b) ? c : k;
  i = k && g(1) ? 7 : 8;
}
