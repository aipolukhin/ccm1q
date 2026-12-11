extern void g(int);
void lin_place_bar(unsigned char c)
{
  switch ( c ) { case 0: g(4); break; case 1: case 7: case 20: case 21: case 22: g(1); break; case 50: case 51: case 52: case 53: case 54: case 55: g(2); break; case 71: case 72: case 73: case 74: case 75: case 76: g(3); break; default: g(0); }
}
void lin_adjacent_runs(unsigned char c)
{
  switch ( c ) { case 1: case 2: case 3: g(1); break; case 4: case 5: case 6: g(2); break; case 7: case 8: case 9: g(3); break; case 100: g(4); break; default: g(0); }
}
void lin_zero_runs(unsigned char c)
{
  switch ( c ) { case 0: g(5); break; case 1: case 2: case 3: case 4: g(1); break; case 10: case 11: case 12: g(2); break; default: g(0); }
}
void lin_runs_to_default(unsigned char c)
{
  switch ( c ) { case 0: g(5); break; case 1: case 2: case 3: case 4: g(1); break; case 10: case 11: case 12: case 13: break; default: g(0); }
}
void lin_singles_runs(unsigned char c)
{
  switch ( c ) { case 0: g(5); break; case 2: g(6); break; case 3: case 4: case 5: case 6: g(1); break; case 30: case 31: case 32: g(2); break; case 40: g(7); break; default: g(0); }
}
void lin_start_one(unsigned char c)
{
  switch ( c ) { case 1: case 2: case 3: g(1); break; case 4: case 5: case 6: case 7: g(2); break; default: g(0); }
}
