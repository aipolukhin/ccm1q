extern void f1(void);
extern int g(int);
int r, t[4];
void j1(void) { asm(" JMP _f1"); }
void j2(int k) { if (k) asm(" JMP _main"); r = g(k); }
void j3(int k) { switch (k) { case 0: r = 1; break; case 1: r = 2; break; case 2: r = 5; break; case 3: r = 7; break; default: r = 0; } }
void j4(int k) { while (k--) { if (t[k] == 3) goto out; } r = 1; out: r = 2; }
void j5(void) { f1(); asm(" JMP _do_flash"); }
