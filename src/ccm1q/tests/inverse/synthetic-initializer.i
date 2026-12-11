int g(int k);
int table[4] = { 1, 2, 3, 4 };
struct pair { int a, b; } pr;
int f(int *p, struct pair *q)
{
  int x = *p;
  int y = table[x & 3];
  int z = q->a + pr.b;
  int *w = &table[1];
  int v = *w + g(y);
  char c = (char)z;
  return x + y + z + v + c;
}
