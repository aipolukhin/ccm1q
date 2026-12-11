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
void a0_Place_Bar(unsigned char c)
{
  switch ( c ) { case 0: g(4); break; case 1: case 7: case 20: case 21: case 22: g(1); break; case 50: case 51: case 52: case 53: case 54: case 55: g(2); break; case 71: case 72: case 73: case 74: case 75: case 76: g(3); break; default: g(0); }
}
