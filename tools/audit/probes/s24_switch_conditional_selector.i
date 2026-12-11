int f(int a, int b, int c) { switch ( a ? b : c ) { case 1: return 5; case 2: return 6; default: return 0; } }
int g(int a, long b) { switch ( a > 3 ? (int)b : a + 1 ) { case 0: return 1; case 4: return 2; case 9: return 3; default: return 4; } }
extern int side(int);
int h(int a, int b) { switch ( (side(a), b) ? a : side(b) ) { case 7: return 1; default: return 0; } }
unsigned char k(unsigned char a, int b) { switch ( b ? a : (unsigned char)(a + 1) ) { case 255: return 1; case 0: return 2; default: return 3; } }
