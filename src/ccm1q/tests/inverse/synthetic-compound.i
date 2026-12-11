int g(int k);
int x;
void f(int k)
{
  if ( k )
  {
    return;
  }
  {
    int t = g(k);
    x = t;
  }
  while ( k-- )
  {
    if ( k == 3 )
    {
      break;
    }
    {
      continue;
    }
  }
  {
    {
      x = 1;
    }
  }
  if ( x ) { goto out; }
  x = 2;
out:
  ;
}
