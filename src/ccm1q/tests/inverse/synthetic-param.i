int g;
int f1(char c, short s, int i, long l, unsigned char uc, unsigned short us)
{
  return c + s + i + (int)l + uc + us;
}
int f2(register int r, register char rc, register short rs)
{
  int k;
  for ( k = 0; k < r; ++k )
    g += rc + rs;
  return g;
}
float f3(float a, double b)
{
  return a * 2.0f + (float)b;
}
int f4(int *p, char *q, int n)
{
  int sum = 0;
  while ( n-- )
    sum += *p++ + *q++;
  return sum;
}
char f5(char a, char b)
{
  char t = a;
  a = b;
  b = t;
  return a + b;
}
