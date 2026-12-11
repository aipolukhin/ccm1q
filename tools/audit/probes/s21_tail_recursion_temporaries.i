extern int tick(void);
int swap_rec(int a, int b, int n)
{
  if ( n <= 0 )
    return a - b;
  return swap_rec(b, a, n - 1);
}
int rotate(int a, int b, int c, int n)
{
  if ( n <= 0 )
    return a * 100 + b * 10 + c;
  return rotate(c, a, b, n - 1);
}
int effects(int a, int n)
{
  if ( n <= 0 )
    return a;
  return effects(a + tick(), n - 1);
}
int mixed(int a, int b, int n)
{
  if ( n <= 0 )
    return a;
  return mixed(b + tick(), a, n - 1);
}
