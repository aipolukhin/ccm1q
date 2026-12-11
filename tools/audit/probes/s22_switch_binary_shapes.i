int b_runs(int v)
{
#pragma switch(NEXT, force_binary)
  switch ( v ) { case 1: case 2: case 3: case 4: return 7; case 10: return 8; case 20: case 21: case 22: return 9; case 100: return 10; default: return 0; }
}
int b_dense(int v)
{
#pragma switch(NEXT, force_binary)
  switch ( v ) { case 1: return 1; case 2: return 2; case 3: return 3; case 4: return 4; case 5: return 5; case 6: return 6; case 7: return 7; case 8: return 8; case 9: return 9; case 10: return 10; default: return 0; }
}
int b_negative(int v)
{
#pragma switch(NEXT, force_binary)
  switch ( v ) { case -5: return 1; case -1: return 2; case 0: return 3; case 3: return 4; case 1000: return 5; default: return 0; }
}
int b_one(int v)
{
#pragma switch(NEXT, force_binary)
  switch ( v ) { case 42: return 1; default: return 0; }
}
int b_two(int v)
{
#pragma switch(NEXT, force_binary)
  switch ( v ) { case 3: return 1; case 4: return 2; default: return 0; }
}
int b_char(unsigned char v)
{
#pragma switch(NEXT, force_binary)
  switch ( v ) { case 0: return 1; case 1: return 2; case 128: return 3; case 250: case 251: case 252: case 253: case 254: case 255: return 4; default: return 0; }
}
int b_long(long v)
{
#pragma switch(NEXT, force_binary)
  switch ( v ) { case 100000L: return 1; case 200000L: case 200001L: return 2; case 300000L: return 3; case 400000L: return 4; case 500000L: case 500001L: case 500002L: return 5; default: return 0; }
}
int b_wide_runs(int v)
{
#pragma switch(NEXT, force_binary)
  switch ( v ) { case 1: case 2: return 1; case 3: case 4: return 2; case 5: case 6: case 7: return 3; case 8: return 4; case 30: case 31: return 5; case 32: return 6; default: return 0; }
}
