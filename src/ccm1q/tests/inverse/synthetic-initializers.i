struct bits { unsigned a : 3; unsigned b : 5; int c : 7; unsigned d : 9; };
struct mixed { char tag; int n; struct bits f; short s[3]; char name[6]; };
struct mixed m1 = { 'x', 42, { 5, 17, -3, 300 }, { 1, 2 }, "ab" };
struct mixed m2[2] = { { 'y', 1 }, { 'z', 2, { 1 }, { 7, 8, 9 }, "hello" } };
union u { int i; char c[4]; } un = { 0x11223344 };
int open[] = { 1, 2, 3, 4, 5 };
char text[] = "open string";
char fixed[10] = "pad";
char cut[4] = "toolong";
int grid[2][3] = { { 1, 2, 3 }, { 4 } };
int counter;
int *where = &counter;
int *later = &open[3];
char *sp = "string pointer";
short shorts[4] = { 1, -1 };
struct bits bitarr[2] = { { 1, 2, 3, 4 }, { 7, 31, -64, 511 } };
int f(int k)
{
  static int local[3] = { 1, 2, 3 };
  static char msg[] = "local";
  static struct bits lb = { 2, 3, 4, 5 };
  return local[k & 1] + msg[k & 3] + lb.a;
}
