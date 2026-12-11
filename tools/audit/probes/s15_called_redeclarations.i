#pragma function(called)
int f1();
int f1(int a, int b);
int f2(int a, int b);
int f2();
int f3(int a, int b) { return a + b; }
int f3();
int f4();
int f4(int a, int b) { return a - b; }
int f5(int, ...);
int f5();
extern int f6();
int use(void) { return f1(1, 2) + f2(3, 4) + f3(5, 6) + f4(7, 8) + f5(9) + f6(10); }
int f6(int a) { return a; }
#pragma function()
