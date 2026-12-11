struct s { int a; const char *p; struct s *next; } sv, *sp;
int arr[8];
int g(int a, int b);
void (*fp)(void);
enum { E1 = 7 };
int f(int k, register int r)
{
  int n = 0x1F + 017 + 42u + 100000L + 0xFFFFFFFFul + 3000000000 + 0;
  int c = 'a' + '\n' + '\0' + 'ab';
  const char *t = "string" "join";
  n += sv.a + sp->a + sp->next->a + arr[k] + arr[k + 1]++ + --arr[2] + E1 + r;
  n += g(k, n) + g(arr[0], sv.p[1]);
  fp();
  n += sizeof("abc") + t[0] + (k ? arr : &arr[1])[0];
  return n + c;
}
