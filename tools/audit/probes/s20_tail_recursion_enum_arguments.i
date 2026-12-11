enum color { red, green = 5, blue };
enum other { one = 1, two };
int walk(enum color c, int n)
{
  if ( n <= 0 )
    return c;
  if ( n & 1 )
    return walk(green, n - 1);
  if ( n & 2 )
    return walk(7, n - 1);
  if ( n & 4 )
    return walk((enum color)two, n - 1);
  return walk(3, n - 1);
}
int pass(enum color c, long n, short s)
{
  if ( n <= 0 )
    return c + s;
  return pass(c, n - 1, (short)(s + 1));
}
