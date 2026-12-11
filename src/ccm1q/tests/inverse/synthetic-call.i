struct pair { int first, second; } p;
int printf(const char *format, ...);
int two(int a, char b);
int three(short a, long b, double c);
int old();
void none(void);
int takes_pair(struct pair q);
int takes_ptr(const char *s, int *ip);
float takes_float(float f);
int x, y, a[4];
char c;
short s;
long l;
float f;
double d;
unsigned char uc;
void f1(int k)
{
  printf("%d %d\n", x, c);
  printf("%f\n", f);
  printf("plain\n");
  printf("%s %ld %u\n", "str", l, uc);
  two(x, x);
  two(c, 300);
  three(c, x, f);
  three(1, 2L, 3.0);
  old(c, s, f, d);
  old();
  none();
  takes_pair(p);
  takes_ptr("abc", a);
  takes_ptr(0, &x);
  takes_float(d);
  takes_float(f);
  x = two(two(1, 2), 3);
  x = three(two(k, c), k + 1, d * 2.0);
  printf("%d %d %d %d %d %d\n", 1, 2, 3, 4, 5, 6);
}
