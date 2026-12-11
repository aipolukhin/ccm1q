#pragma function(called)
extern int pops(int, int);
int defined_called(int a, int b) { return a - b; }
#pragma function()
int caller_of_called(int a) { return defined_called(a, 1) + pops(a, 2); }
#pragma function(called)
extern void many(char, short, long, double, float, char *, struct tag *);
extern int none();
extern int variadic(int, ...);
long sum_called(char c, short s, long l, double d) { return c + s + l + (long)d; }
#pragma function()
int use_all(void) { many(1, 2, 3, 4.0, 5.0f, 0, 0); return none() + variadic(1, 2, 3) + (int)sum_called(1, 2, 3, 4.0); }
