struct flags { unsigned a : 3; unsigned b : 5; unsigned c : 1; int d : 7; unsigned e : 16; } f, *fp;
struct small { unsigned char lo : 4; unsigned char hi : 4; } s;
int x, y;
unsigned u;
int g(int k);
void b1(int k)
{
  f.a = 5;
  f.b = k;
  f.c = 1;
  f.c = 0;
  f.d = -3;
  f.e = 0xffff;
  f.e = u;
  fp->b = k + 1;
  fp->a = 7;
  s.lo = 15;
  s.hi = k;
  x = f.a;
  y = f.b + f.d;
  u = fp->e;
  x = s.hi;
  if ( f.c )
    y = 2;
  f.b = g(f.a);
}
