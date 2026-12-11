int auto_dense3(int v)
{
  switch ( v ) { case 1: return 100; case 2: return 101; case 3: return 102; default: return 0; }
}
int auto_dense12(int v)
{
  switch ( v ) { case 0: return 100; case 1: return 101; case 2: return 102; case 3: return 103; case 4: return 104; case 5: return 105; case 6: return 106; case 7: return 107; case 8: return 108; case 9: return 109; case 10: return 110; case 11: return 111; default: return 0; }
}
int auto_sparse10(int v)
{
  switch ( v ) { case 1: return 100; case 2: return 101; case 3: return 102; case 5: return 103; case 8: return 104; case 13: return 105; case 21: return 106; case 34: return 107; case 55: return 108; case 89: return 109; default: return 0; }
}
int auto_sparse25(int v)
{
  switch ( v ) { case 3: return 100; case 10: return 101; case 31: return 102; case 66: return 103; case 115: return 104; case 178: return 105; case 255: return 106; case 346: return 107; case 451: return 108; case 570: return 109; case 703: return 110; case 850: return 111; case 1011: return 112; case 1186: return 113; case 1375: return 114; case 1578: return 115; case 1795: return 116; case 2026: return 117; case 2271: return 118; case 2530: return 119; case 2803: return 120; case 3090: return 121; case 3391: return 122; case 3706: return 123; case 4035: return 124; default: return 0; }
}
int auto_wide6(int v)
{
  switch ( v ) { case 1: return 100; case 1000: return 101; case 20000: return 102; case 300000: return 103; case 4000000: return 104; case 50000000: return 105; default: return 0; }
}
int auto_chars(int v)
{
  switch ( v ) { case 65: return 100; case 69: return 101; case 73: return 102; case 75: return 103; case 77: return 104; case 80: return 105; case 82: return 106; case 83: return 107; case 84: return 108; case 88: return 109; case 90: return 110; default: return 0; }
}
int auto_runs(int v)
{
  switch ( v ) { case 1: case 2: case 3: case 4: return 7; case 40: case 41: case 42: return 8; case 900: return 9; case 1000: case 1001: return 10; default: return 0; }
}
