int (*fp)(int, char *);
int *(*table[4])(void);
char * const volatile cvp;
const char * volatile * pp;
int grid[3][4][5];
int (*row)[5];
typedef int (*handler)(int (*)(void), long [2]);
handler handlers[2];
int g(int (*f)(void), int a[], int b[3]);
int f(int n)
{
  int local[2][3];
  int (*lp)[3] = local;
  int *(*q)(void) = table[1];
  return sizeof(int (*)[3]) + sizeof(char *[2]) + (int)(long)q + lp[0][n] + g(0, 0, 0) + (int)sizeof(handler);
}
