extern void g(int);
void a0_Enter_Param(unsigned char c)
{
  switch ( c ) { case 1: g(1); break; case 7: g(2); break; case 8: g(3); break; case 9: g(4); break; case 10: g(5); break; case 20: case 21: case 22: g(6); break; case 50: g(7); break; case 51: g(8); break; case 52: g(9); break; case 53: g(10); break; case 54: g(11); break; case 55: g(12); break; default: g(0); }
}
void a0_Text_Entry(unsigned char c)
{
  switch ( c ) { case 0: case 3: case 12: case 33: g(1); break; case 11: g(2); break; case 19: g(3); break; case 24: g(4); break; case 32: g(5); break; case 38: g(6); break; case 43: case 69: case 78: g(7); break; case 45: case 83: case 87: g(8); break; case 46: g(9); break; case 48: g(10); break; case 49: g(11); break; case 50: g(12); break; case 51: g(13); break; case 52: g(14); break; case 53: g(15); break; case 54: g(16); break; case 55: g(17); break; case 56: g(18); break; case 57: g(19); break; default: g(0); }
}
void a0_adj_contr(unsigned char c)
{
  switch ( c ) { case 3: case 19: case 83: case 87: g(1); break; case 11: case 12: case 69: case 78: g(2); break; case 32: g(3); break; case 33: g(4); break; case 34: g(5); break; default: g(0); }
}
void a0_uprint(unsigned char c)
{
  switch ( c ) { case 69: case 71: case 101: case 102: case 103: g(1); break; case 88: case 112: g(2); break; case 99: g(3); break; case 100: case 105: g(4); break; case 110: g(5); break; case 111: g(6); break; case 115: g(7); break; case 117: g(8); break; case 120: g(9); break; default: g(0); }
}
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
