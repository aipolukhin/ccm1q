enum color { red, green = 5, blue, last = -3, wide = 300, big = 70000 };
enum small { s0, s1, s2 };
enum signed_small { n1 = -100, n2 = 100 };
enum mid { m1 = -30000, m2 = 30000 };
typedef enum { ta = 1 << 3, tb = ta | 1, tc } tagless;
enum color pick(int k)
{
  enum local { la = 2, lb } l = lb;
  return k ? green : (enum color)l;
}
int size_of_all(void)
{
  return sizeof(enum color) + sizeof(enum small) + sizeof(enum mid) + sizeof(tagless);
}
