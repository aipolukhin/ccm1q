typedef int pair_array[2];
typedef int function_type(void);
int x;
void f(void) { (pair_array)x; }
void g(void) { (function_type)x; }
