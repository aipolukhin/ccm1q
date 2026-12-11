extern int g3(int, int, int);
extern int g8(double, double, double, double, double, double, double, double);
#pragma stack_cleanup(0)
int c0(int a) { return g3(a, 1, 2) + g3(a, 3, 4) + g3(a, 5, 6); }
#pragma stack_cleanup(8)
int c8(int a) { return g3(a, 1, 2) + g3(a, 3, 4) + g3(a, 5, 6); }
#pragma stack_cleanup(64)
int c64(double a) { return g8(a, a, a, a, a, a, a, a) + g8(a, a, a, a, a, a, a, 1.0); }
#pragma stack_cleanup(65)
int c65(double a) { return g8(a, a, a, a, a, a, a, a) + g8(a, a, a, a, a, a, a, 1.0); }
#pragma stack_cleanup(2147483647)
int cmax(double a) { return g8(a, a, a, a, a, a, a, a) + g3(1, 2, 3) + g8(a, a, a, a, a, a, a, 1.0); }
#pragma stack_cleanup()
int cdefault(int a) { return g3(a, 1, 2) + g3(a, 3, 4) + g3(a, 5, 6); }
