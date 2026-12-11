int n1(int v)
{
#pragma switch(NEXT, Force_Linearu)
  switch ( v ) { case 1: return 100; case 2: return 101; case 3: return 102; case 5: return 103; case 8: return 104; case 13: return 105; case 21: return 106; case 34: return 107; case 55: return 108; case 89: return 109; default: return 0; }
}
int n2(int v)
{
#pragma switch(next, FORCE_DIRECT)
  switch ( v ) { case 1: return 100; case 2: return 101; case 3: return 102; case 5: return 103; case 8: return 104; case 13: return 105; case 21: return 106; case 34: return 107; case 55: return 108; case 89: return 109; default: return 0; }
}
int n3(int v)
{
#pragma switch(Next, force_linears)
  switch ( v ) { case 1: return 100; case 2: return 101; case 3: return 102; case 5: return 103; case 8: return 104; case 13: return 105; case 21: return 106; case 34: return 107; case 55: return 108; case 89: return 109; default: return 0; }
}
int n4(int v)
{
#pragma switch(NEXT, force_sdirect)
  switch ( v ) { case 1: return 100; case 2: return 101; case 3: return 102; case 5: return 103; case 8: return 104; case 13: return 105; case 21: return 106; case 34: return 107; case 55: return 108; case 89: return 109; default: return 0; }
}
int n5(int v)
{
#pragma switch(NEXT, NOFREQ)
  switch ( v ) { case 1: return 100; case 2: return 101; case 3: return 102; case 5: return 103; case 8: return 104; case 13: return 105; case 21: return 106; case 34: return 107; case 55: return 108; case 89: return 109; default: return 0; }
  switch ( v ) { case 1: return 200; case 2: return 201; case 3: return 202; default: return 0; }
}
#pragma switch(ALL, NOFREQ)
int a1(int v) { switch ( v ) { case 1: return 5; case 2: return 6; case 3: return 7; case 4: return 8; case 9: return 1; default: return 0; } }
#pragma switch(all, freq)
int a2(int v) { switch ( v ) { case 1: return 5; case 2: return 6; case 3: return 7; case 4: return 8; case 9: return 1; default: return 0; } }
