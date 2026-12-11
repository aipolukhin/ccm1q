/* statement 00411a57's ifs, elses and do loops (inv_statement_if_generate), traced: the original compiler trace
   @expect shapes i1 if=1 else=0 do=0
   @expect shapes i2 if=1 else=1 do=0
   @expect shapes i3 if=1 else=0 do=0
   @expect shapes i4 if=2 else=2 do=0
   @expect shapes d1 if=0 else=0 do=1
   @expect shapes d2 if=1 else=0 do=1
   @expect shapes r1 if=1 else=0 do=0
   @expect shapes w1 if=0 else=0 do=0
   @expect shapes d3 if=0 else=0 do=2
   @expect switches s1 1
   @expect switches s2 1
   @expect switches s3 1
   @expect switches s4 1
   @expect switches s5 1
   @expect switches s6 1
   @expect switches s7 1
   @expect switches s9 1
   @expect switches s10 1
   @expect shapes c1 if=2 else=1 do=0
   @expect shapes c2 if=3 else=1 do=0
   @expect shapes c3 if=5 else=1 do=0
   @expect chains o1 1
   @expect chains o2 1
   @expect chains a1 1
   @expect chains m1 1
   @expect chains m2 1
   @expect chains e1 1
   @expect chains n1 1
   @expect chains c1 1
   @expect chains c2 1
   @expect chains c3 1
   @expect chains i3 1
   @expect chains x1 1
   @expect whiles w2 1
   @expect whiles w3 1
   @expect fors f5 1
   @expect fors f6 1
   @expect fors f7 1
   @expect whiles w4 1
   @expect fors f8 1
   @expect fors f9 1
   @expect shapes t1 if=5 else=5 do=0
   @expect shapes t3 if=2 else=2 do=0
   @expect switches s11 1
   @expect switches s12 1
   @expect switches s13 1
   @expect fors f10 1
   @expect gotochains g5 2
   @expect gotochains g4 1
   @expect gotochains g2 0
   @expect switches j1 1
   @expect switches j2 1
   @expect switches j3 1
   @expect fors j1 1
   @expect forloops p1 1
   @expect forsteps p1 1   (its step the empty body's statement's last expression, on genblk's own trees)
   @expect forloops p2 1
   @expect forsteps p2 1
   @expect forloops p3 0
   a for's constant bound (the init folds the first test: a do's shape, traced: the original compiler trace f2/w2):
   its step and test on the for's line, gone, in the body's last statement (p4); a while's test (p5) and a do's
   `while (c);` (p6) their own lines' statements
   @expect forloops p4 1
   @expect forloops p5 0
   @expect forloops p6 0
   @expect whiles f8 1
   @expect shapes w4 if=1 else=0 do=0
   @expect shapes f7 if=1 else=0 do=1
   @expect shapes f5 if=0 else=0 do=0
   @expect shapes f6 if=1 else=1 do=0
   @expect shapes w2 if=0 else=0 do=1
   @expect shapes d4 if=1 else=0 do=2
   @expect shapes x1 if=2 else=0 do=0
   @expect shapes w5 if=2 else=1 do=0
   @expect shapes w6 if=0 else=0 do=1
   @expect whiles w6 1
   @expect shapes w7 if=0 else=0 do=1
   @expect whiles w7 1
   @expect whiles w8 1
   @expect whiles w9 1
   @expect whiles w10 1
   @expect shapes w10 if=0 else=0 do=2
   @expect dochains dc 1
   @expect shapes dc if=1 else=0 do=1
   @expect dochains dw 1
   an if's condition from its branch's tree (inv_codexp_condition_negation): EQ 86 -> NE 87, LT 88 -> GE 91, GT 89 -> LE
   90, LNOT 18 of a variable -> the variable 9
   @expect negation 86 87
   @expect negation 88 91
   @expect negation 89 90
   @expect negation 18 9 */
int g, h, k;
int f(int);
void i1(void) { if (g) h = 1; k = 2; }
void i2(void) { if (g == 3) h = 1; else h = 2; k = 2; }
void i3(void) { if (g) { if (h) k = 1; } k = 3; }
void i4(void) { if (g) { h = 1; } else if (h) { k = 1; } else { k = 2; } g = 0; }
void d1(void) { do { g++; } while (g < 10); h = 1; }
void d2(void) { do { if (h) k++; g++; } while (f(g)); }
int r1(void) { if (g) return 1; h = 2; return 0; }
void w1(void) { while (g) { if (h) break; h++; } k = 1; }
void d3(void) { do { while (!h) ; h = 0; g++; } while (g < 9600); }
void s1(void) { switch (g) { case 0: h = 1; break; case 1: h = 2; break; case 2: h = 3; break; } k = 1; }
void s2(void) { switch (g) { case 0: h = 1; break; case 1: h = 2; break; default: h = 9; break; } k = 1; }
void s3(void) { switch (g) { case 3: h = 1; case 11: h = 2; break; case 19: h = 5; break; case 32: k = 4; } k = 1; }
void s4(void) { switch (g) { case 0: case 1: case 2: h = 1; break; case 4: h = 2; break; case 5: h = 3; break; default: h = 0; } k = 7; }
void s5(void) { switch (g) { case 0: h = 1; break; case 1: h = 2; break; case 2: h = 3; break; default: return; } k = 1; }
void c1(void) { if (g == 0) { if (k == 69 || k == 87) h |= 2; } else { h = 5; k = 2; } k = 1; }
void c2(void) { if (g == 0) { h = 3; if (k == 69 || k == 87) h |= 2; } else { if (k < 0) h = 5; k = 2; } k = 1; }
void c3(void) { if (g == 0) { if (h == 1) k = 4; if (k == 69 || k == 87) h |= 2; } else { if (k < 0) h = 5; if (h > 2) k = 2; } k = 1; }
void o1(void) { if (k == 69 || k == 87) h |= 2; g = 1; }
void o2(void) { if (k == 1 || k == 2 || k == 3) h = 4; g = 1; }
void a1(void) { if (k > 0 && h < 9) g = 3; h = 1; }
void m1(void) { if (k == 1 || h == 2 && g == 3) g = 5; h = 1; }
void m2(void) { if ((k == 1 || h == 2) && g == 3) g = 5; h = 1; }
void e1(void) { if (k == 69 || k == 87) h = 2; else h = 3; g = 1; }
void n1(void) { if (g == 0) { if (k == 69 || k == 87) h |= 2; } else { h = 5; k = 2; } k = 1; }
void x1(void) { if (g == 0 || h) { k = 1; if (k > h) g = 2; else goto E; } else { E: h = 4; } k = 7; }
void w2(void) { while (g) { while (!h); k++; } }
void d4(void) { if (g == 19) { while (h != 17); } while ((k & 384) != 384); g = 1; }
void w3(void) { while (g) { if (h & 8) k = 1; else if (h & 16) k = 2; else { if (!(h & 128)) break; k = 3; break; } } }
void f5(void) { for (;;) { g++; if (h) continue; if (g > 5) break; k++; } h = 1; }
void f6(void) { for (;;) { if (f(g) == 1) { k = 1; } else if (f(g) == 2) { k = 2; } } }
void f7(void) { for (;;) { g = 0; for (;;) { if (!g) continue; if (g == 4) { h = g; break; } k = 0; g++; } h = 3; if (h == k) break; } k = 1; }
void w4(void) { if (g) { h = 1; k = 2; } while (k) k--; g = 3; }
void w5(void) { if (g > 3) h = (h & 3) + 8; else h = (h & 3) + 4; while (k != 37) { if (k == 38) h = 1; f(h); } g = 3; }
void w6(void) { while (g > 0) { do { h = 0x4000; } while (!(k & 0x40)); h = 3; g--; } }
void w7(void) { while ((g != 0 && k == 0) || h > 0) { do { h = 0x4000; } while (!(k & 0x40)); h = 3; g--; } }
void w8(void) { g += h - 1; while (k != 46 && k == 48) { k = 0; g--; } }
void w9(void) { g += h - 1; while (k != 46 && k == 48) { k = 0; g--; } h = 1; }
void w10(void) { while (g > 0) { do { h = 0x4000; while (!(k & 0x80)); h &= 0x7F; } while (!(k & 0x40)); h = 3; g--; } }
void dc(void) { h = 0; do { h++; if (k) g = k; } while (g != 5 && h != 2); k = 1; }
void dw(void) { while (k != 37 && k != 38 && k != 32); h = 1; }
void f8(void) { for (;;) { while (g) { h++; g--; } if (k) continue; h = 2; } }
void s6(void) { switch (g) { case 1: h = 1; break; case 2: h = 2; break; case 9: k = 3; break; } }
void s7(void) { while (g) { switch (h) { case 1: k = 1; break; case 2: k = 2; break; case 5: k = 4; break; default: continue; } k++; } }
void s9(void) { for (;;) { g++; switch (h) { case 1: k = 1; continue; case 2: k = 2; break; case 7: k = 7; break; } h = 0; } }
void s10(void) { while (g) { switch (h) { case 1: k = 1; break; case 2: k = 2; continue; case 3: k = 3; goto out; case 6: k = 6; break; } k++; } out: h = 0; }
void f9(void) { if (g) goto in; for (;;) { h++; if (h & 1) continue; in: k++; } }
void t1(void) { if (g) { if (h == 1) k = 1; else if (h == 2) k = 2; else k = 3; } else { if (h == 4) k = 4; else if (h == 5) k = 5; else k = 6; } g = 0; }
void t3(void) { if (g) { if (h == 1) k = 1; else k = 3; } else k = 7; g = 0; }
unsigned char a[20];
void s11(unsigned char id, int x) { switch (id) { case 0: case 1: case 2: case 3: case 4: case 5: a[id] = 0; if (x != 1) return; a[id] = 1; return; case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: g = f(x); return; case 14: h = x; return; case 15: k = x; return; case 16: g = 3; return; case 17: h = 4; return; case 18: k = 5; return; case 19: g = 48 + x; } }
unsigned short sf;
void s12(void) { switch (sf) { case 0: case 1: case 4: case 5: break; default: if (k & 2) h = 3; else h = 4; f(h); } }
void s13(void) { switch (sf) { case 0: case 1: case 4: case 5: break; default: h = 3; f(h); } k = 1; }
void f10(void) { for (;;) { g = 0; again: h++; if (h & 1) continue; if (h > 9) break; k++; } if (k) { k = 0; goto again; } }
void g5(void) { if (k == 8) { if (g == 3 || g == 5) goto out; } else { if (h == 3 || h == 5 || h == 7) goto out; } k = 2; out: h = 0; }
void g2(void) { h = 1; if (g == 3 && k == 5) goto out; k = 2; out: h = 0; }
void g4(void) { for (;;) { h++; if (g == 3 || k == 4) continue; k = 2; if (h > 9) break; } }
void j1(void) { top: g = 0; for (;;) { h++; switch (k) { case 38: goto top; case 32: g = 1; break; case 33: g = 2; break; case 37: goto out; } k = 0; } out: h = 0; }
void j2(void) { top: g = 0; for (;;) { h++; switch (k) { case 32: g = 1; break; case 38: goto top; case 33: g = 2; break; case 37: goto out; } k = 0; } out: h = 0; }
void j3(void) { top: g = 0; for (;;) { h++; switch (k) { case 32: g = 1; break; case 33: g = 2; case 37: goto out; } k = 0; } out: h = 0; }
void p1(int d)
{
  int w;
  for (w = 0; w < d; w++)
    ;
}
void p2(int n)
{
  int i;
  for (i = 0; i < n; i++) {
    if (a[i])
      continue;
    a[i] = g;
  }
  h = 1;
}
void p3(int n)
{
  int i;
  i = 0;
  while (i < n) {
    a[i] = g;
    i++;
  }
  h = 1;
}
void p4(void)
{
  int i;
  for (i = 0; i < 10; i++)
    a[i] = g;
  h = 1;
}
void p5(void)
{
  int i;
  i = 0;
  while (i < 10) {
    a[i] = g;
    i++;
  }
  h = 1;
}
void p6(void)
{
  int i;
  i = 0;
  do {
    a[i] = g;
    i++;
  } while (i < 10);
  h = 1;
}
