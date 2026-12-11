int x, y, *ip, *jp, a[4];
char c;
unsigned short us;
long l;
double d, e;
void *vp;
struct pair { int first, second; } p, q, *pp;
void f2(void);
void f3(void);
void f1(int k)
{
  x = k ? y : 3;
  x = k ? 3 : y;
  x = k ? c : us;
  l = k ? x : l;
  d = k ? d : e;
  d = k ? x : d;
  ip = k ? ip : jp;
  ip = k ? 0 : ip;
  ip = k ? ip : 0;
  vp = k ? vp : ip;
  p = k ? p : q;
  k ? f2() : f3();
  x = 1 ? y : 2;
  x = 0 ? y : 2;
  x = (k > 2) ? a[k] : a[0];
  x = !k ? y : x;
  x = k ? (y ? 1 : 2) : 3;
  c = k ? c : 'a';
  x = (k ? ip : jp)[1];
  x = k ? 4 : 5;
}
