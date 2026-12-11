extern void a(void), b(void), c(void), d(void), e(void);
unsigned char uc;
signed char sc;
unsigned short us;
short ss;
int ii;
long ll;
void runs_uc(void) { switch ( uc ) { case 1: case 2: case 3: case 4: a(); break; case 100: case 101: case 102: b(); break; case 200: c(); break; } }
void runs_ss(void) { switch ( ss ) { case 1: case 2: case 3: case 4: a(); break; case 1000: case 1001: case 1002: b(); break; case 3000: c(); break; } }
void runs_ii(void) { switch ( ii ) { case 0: case 1: case 2: a(); break; case 50: b(); break; case 51: c(); break; case 900: case 901: case 902: case 903: d(); break; } }
void runs_ll(void) { switch ( ll ) { case 5: case 6: case 7: a(); break; case 70000: b(); break; case 70001: case 70002: case 70003: c(); break; } }
void runs_default(void) { switch ( us ) { case 10: case 11: case 12: a(); break; case 20: b(); break; case 4000: c(); break; default: d(); } }
void runs_fall(void) { switch ( ii ) { case 1: a(); break; case 300: case 301: case 302: break; case 600: c(); break; } e(); }
void singles_fall(void) { switch ( us ) { case 3: a(); break; case 700: b(); break; case 1500: break; } e(); }
void pairs_sc(void) { switch ( sc ) { case -3: case -2: a(); break; case 40: case 41: b(); break; case 90: c(); break; } }
void wide_ii(void) { switch ( ii ) { case 1: case 2: case 3: a(); break; case 10: case 11: case 12: case 13: case 14: b(); break; case 5000: c(); break; case 9000: d(); break; } }
