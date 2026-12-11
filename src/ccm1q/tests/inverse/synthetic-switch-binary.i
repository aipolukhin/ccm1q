/* switch_binary 00476dd8's trees (emit_binary_tree 00476ee4): case tables emit_switch scores best as a compare tree
   (the recorded example `switch (pHSurvey->Flags)`: 0..1, 4..5 to one label).  test_real_switch: every binary switch read
   back in both statement shapes (switch rule switch_binary_tree). */
extern void a(void), b(void), c(void), d(void), e(void);
struct S { char pad[0x7C]; unsigned short Flags; };
extern struct S *pS;
unsigned char uc;
unsigned short us;
short ss;
int ii;
void header(void) { switch ( pS->Flags ) { case 0: case 1: case 4: case 5: break; default: a(); } b(); }
void two_runs(void) { switch ( us ) { case 2: case 3: a(); break; case 7: case 8: b(); break; default: c(); } }
void runs_us(void) { switch ( us ) { case 1: case 2: case 3: a(); break; case 10: case 11: b(); break; case 20: case 21: case 22: c(); break; default: d(); } }
void runs_uc(void) { switch ( uc ) { case 0: case 1: a(); break; case 5: case 6: b(); break; case 9: case 10: c(); break; case 14: case 15: d(); break; } e(); }
void singles(void) { switch ( ii ) { case 3: a(); break; case 9: b(); break; case 27: c(); break; case 81: d(); break; case 243: e(); break; } }
void mixed(void) { switch ( ss ) { case 1: a(); break; case 4: case 5: case 6: b(); break; case 30: c(); break; case 31: case 32: d(); break; case 90: e(); break; default: a(); } }
void edge_low(void) { switch ( us ) { case 0: a(); break; case 2: case 3: b(); break; case 60: c(); break; default: d(); } }
void edge_pairs(void) { switch ( uc ) { case 1: case 2: a(); break; case 4: b(); break; case 6: case 7: c(); break; case 200: d(); break; } }
void sparse_us(void) { switch ( us ) { case 1: a(); break; case 100: b(); break; case 1000: c(); break; case 5000: d(); break; case 9000: e(); break; case 20000: a(); break; case 30000: b(); break; default: c(); } }
void sparse_uc(void) { switch ( uc ) { case 1: a(); break; case 20: b(); break; case 40: c(); break; case 60: d(); break; case 80: e(); break; case 100: a(); break; case 120: b(); break; case 140: c(); break; case 160: d(); break; } }
void sparse_ii(void) { switch ( ii ) { case 0: a(); break; case 2: b(); break; case 4: c(); break; case 6: d(); break; case 8: e(); break; case 10: a(); break; case 12: b(); break; case 14: c(); break; case 16: d(); break; case 18: e(); break; default: a(); } }
void ends_uc(void) { switch ( uc ) { case 0: a(); break; case 1: b(); break; case 2: c(); break; case 100: d(); break; case 254: e(); break; case 255: a(); break; default: b(); } }
void single_none(void) { switch ( us ) { case 10: case 11: case 12: b(); break; case 500: c(); break; case 900: case 901: d(); break; default: a(); } }
void singles_runs(void) { switch ( us ) { case 100: case 101: b(); break; case 200: c(); break; case 300: d(); break; case 301: case 302: e(); break; case 400: a(); break; case 500: case 501: b(); break; default: c(); } }
void single_middle(void) { switch ( us ) { case 100: case 101: b(); break; case 300: e(); break; case 500: case 501: d(); break; default: a(); } }
void single_middle_uc(void) { switch ( uc ) { case 10: case 11: b(); break; case 100: e(); break; case 254: case 255: d(); break; default: a(); } }
void single_middle_low(void) { switch ( uc ) { case 0: case 1: b(); break; case 100: e(); break; case 200: case 201: d(); break; default: a(); } }
