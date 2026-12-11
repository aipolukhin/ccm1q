int g, h;
int f0(void);
int f2(void)
{
  if ( g > 10 )
    return g;
  ++g;
  return f2();
}
int f5(int n)
{
  if ( n )
    return f0();
  return 2;
}
int f6()
{
  if ( g < 3 )
    return 0;
  --g;
  return f6(g, h);
}
int f7()
{
  if ( h )
    return 1;
  h = 1;
  return f7(h++, g++);
}
