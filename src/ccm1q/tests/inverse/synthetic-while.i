struct S { int a[45]; struct S *next; };
struct S H; struct S *P; struct S *C;
int g, h, arr[10];
int f(int);
void w1(void) { while (g < 10) g++; }
void w2(void) { P = (struct S *)0x404070; H = *P; while (C != H.next) { P = H.next; H = *P; } }
void w3(void) { int i; for (i = 0; i < 10; i++) arr[i] = 0; }
void w4(void) { while (f(g)) h++; }
void w5(void) { int i, j; for (i = 0; i < 10; i++) for (j = 0; j < i; j++) h += j; }
void w6(void) { while (g) { if (h) continue; h++; } }
void w7(void) { do { g++; } while (g < 10); }
void w8(void) { P = (struct S *)0x404070; H = *P; goto t; b: P = H.next; H = *P; t: if (C != H.next) goto b; }
void w9(void) { while (1) { if (g) break; g++; } }
void w10(void) { int i; for (i = 0; i < 10; i++) { if (arr[i]) break; } h = i; }
void w11(void) { while (g) { while (h) h--; g--; } h = 3; }
void w12(void) { int i; for (i = 0; i < g; i++) { if (arr[i] == 3) { h = 1; } else { h = 2; } } }
