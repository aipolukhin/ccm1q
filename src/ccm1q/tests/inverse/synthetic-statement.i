int g, h;
char c;
struct bits { unsigned f : 3; } b;
int f(int);
void loop00(int n)
{
  int i;
  for ( i = 0; i < n; i++ ) g += i;
}
void loop01(int n)
{
  int i;
  for ( ; ; ) { if ( g > 10 ) break; g++; }
}
void loop02(int n)
{
  int i;
  for ( i = n; i; ) ;
}
void loop03(int n)
{
  int i;
  for ( ; 1 ; ) ;
}
void loop04(int n)
{
  int i;
  for ( g; 0; g ) ;
}
void loop05(int n)
{
  int i;
  while ( n-- ) { if ( n == 3 ) continue; h += n; }
}
void loop06(int n)
{
  int i;
  while ( 1 ) { if ( h ) break; h = 1; }
}
void loop07(int n)
{
  int i;
  while ( 0 ) h = 2;
}
void loop08(int n)
{
  int i;
  while ( g < 5 ) ;
}
void loop09(int n)
{
  int i;
  while ( 0 ) ;
}
void loop10(int n)
{
  int i;
  do { g++; } while ( g < 20 );
}
void loop11(int n)
{
  int i;
  do g--; while ( 0 );
}
void loop12(int n)
{
  int i;
  do { if ( g ) break; continue; } while ( 1 );
}
void loop13(int n)
{
  int i;
  ;
}
int jumps(int x)
{
  if ( x ) goto out;
  x++;
back:
  x += 2;
  if ( x < 10 ) goto back;
out:
  if ( x > 2 ) return x; else if ( x < 0 ) return -x;
  { int y = x; { y++; } x = y; }
  return x + 1;
}
int sel(int v)
{
  int r = 0;
  switch ( v ) { case 1: case 2: r = 1; break; case 300: r = 2; default: r += 3; }
  switch ( c ) { case 1: r++; break; case 'a': r--; }
  switch ( b.f ) { case 1: return 7; }
  switch ( v ) case 4: r = 9;
  switch ( v ) { case 1: switch ( r ) { case 0: r = 1; break; default: r = 2; } break; }
  return r;
}
void calls(void)
{
  f(1);
  g = f(2) ? f(3) : 4;
  if ( f(4) && g ) h = 1;
  return;
}
long noval(int x)
{
  if ( x ) return;
  return 1;
}
int unfit(void)
{
  switch ( c ) { case 300: return 1; case 2: return 2; }
  return 0;
}
