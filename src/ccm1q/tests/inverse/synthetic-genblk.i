struct packed { unsigned a : 3; unsigned b : 5; int c : 7; unsigned d : 9; };
struct packed pk = { 5, 17, -3, 300 };
struct packed pks[2] = { { 1, 2, 3, 4 }, { 7, 31, -64, 511 } };
double dd;
char text[] = "genblk data line";
char text2[40] = "padded";
char *pointer = "pooled string";
static int zeros[64];
static char buffer[100];
int counter = 7;
int g(int k);
int early(int k)
{
  if ( k > 3 )
    return 1;
  if ( k < -3 )
    return g(k);
  return 2;
}
int regparam(register int k, register int m)
{
  int s = 0;
  while ( k-- )
    s += m;
  return s;
}
int local_static(int k)
{
  static int seen[10];
  static int scale = 3;
  seen[k & 7] += k;
  return seen[k & 7] * (int)scale;
}
int many(int a, int b, int c, int d, int e, int f)
{
  int x = a + b, y = c * d, z = e - f;
  if ( x > y )
    return z;
  return early(x) + early(y) + early(z);
}
