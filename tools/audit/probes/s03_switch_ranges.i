int runs_linearu(long v)
{
#pragma switch(NEXT, force_linearu)
  switch ( v ) { case 1: case 2: case 3: case 4: return 7; case 40: case 41: case 42: return 8; case 900: return 9; case 1000: case 1001: return 10; default: return 0; }
}
int runs_linears(long v)
{
#pragma switch(NEXT, force_linears)
  switch ( v ) { case 1: case 2: case 3: case 4: return 7; case 40: case 41: case 42: return 8; case 900: return 9; case 1000: case 1001: return 10; default: return 0; }
}
int runs_binary(long v)
{
#pragma switch(NEXT, force_binary)
  switch ( v ) { case 1: case 2: case 3: case 4: return 7; case 40: case 41: case 42: return 8; case 900: return 9; case 1000: case 1001: return 10; default: return 0; }
}
int runs_sdirect(long v)
{
#pragma switch(NEXT, force_sdirect)
  switch ( v ) { case 1: case 2: case 3: case 4: return 7; case 40: case 41: case 42: return 8; case 900: return 9; case 1000: case 1001: return 10; default: return 0; }
}
int runs_direct(long v)
{
#pragma switch(NEXT, force_direct)
  switch ( v ) { case 1: case 2: case 3: case 4: return 7; case 40: case 41: case 42: return 8; case 900: return 9; case 1000: case 1001: return 10; default: return 0; }
}
int wide_linearu(long v)
{
#pragma switch(NEXT, force_linearu)
  switch ( v ) { case 1: return 5; case 70000: return 6; case 200000: return 7; case 300001: return 8; case 4000000: return 9; case 4000001: return 10; case 4000002: return 10; default: return 0; }
}
int wide_linears(long v)
{
#pragma switch(NEXT, force_linears)
  switch ( v ) { case 1: return 5; case 70000: return 6; case 200000: return 7; case 300001: return 8; case 4000000: return 9; case 4000001: return 10; case 4000002: return 10; default: return 0; }
}
int wide_binary(long v)
{
#pragma switch(NEXT, force_binary)
  switch ( v ) { case 1: return 5; case 70000: return 6; case 200000: return 7; case 300001: return 8; case 4000000: return 9; case 4000001: return 10; case 4000002: return 10; default: return 0; }
}
int wide_sdirect(long v)
{
#pragma switch(NEXT, force_sdirect)
  switch ( v ) { case 1: return 5; case 70000: return 6; case 200000: return 7; case 300001: return 8; case 4000000: return 9; case 4000001: return 10; case 4000002: return 10; default: return 0; }
}
int chr_auto(char c)
{
  switch ( c ) { case 'A': return 1; case 'E': return 2; case 'I': return 3; case 'K': return 4; case 'M': return 5; case 'P': return 6; case 'R': return 7; case 'T': return 8; default: return 0; }
}
int uns_auto(unsigned short c)
{
  switch ( c ) { case 3: return 1; case 9: return 2; case 27: return 3; case 81: return 4; case 243: return 5; case 729: return 6; case 2187: return 7; default: return 0; }
}
