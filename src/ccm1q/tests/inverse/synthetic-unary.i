int a, b, *p, arr[10];
struct s { int x; char c[3]; } sv;
typedef struct s S;
int g(int k);
int f(int k)
{
  int n = sizeof a + sizeof(int) + sizeof(sv.c) + sizeof(S) + sizeof arr[2] + sizeof(a + b);
  n += +k;
  n += !k;
  n += ~k;
  ++a;
  --b;
  n += -*p;
  p = &arr[3];
  return n + sizeof(*p) + sizeof -k;
}
