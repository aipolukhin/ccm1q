extern int g;
static int s;
static const int table[3] = {1, 2, 3};
extern int f(int);
static int local_function(int x) { return x + s; }
int calls(int i) { s = table[i % 3]; return f(i) + local_function(i) + g + table[1]; }
const int *where(void) { return &table[2]; }
int (*pointer(void))(int) { return local_function; }
