unsigned char uc;
signed char sc;
char pc;
short s1;
signed short s2;
unsigned short us;
long l1;
unsigned long ul;
signed s;
unsigned u;
float fl;
double db;
long double ld;
long float lf;
const volatile int cvi;
volatile unsigned long vul;
typedef int myint;
const myint cmi = 3;
volatile myint vmi;
extern int ext;
static long stl;
struct fwd;
struct fwd *fwd_ptr;
struct fwd { int x; };
union un;
union un *un_ptr;
enum en { e0, e1 };
enum en en_var;
typedef struct { char a; short b; } anon_t;
anon_t at;
void v(void);
int f(register int r)
{
  auto int a = r;
  static const char tbl[2] = { 1, 2 };
  register unsigned char rc = 3;
  return a + tbl[1] + rc + cmi + (int)sizeof(struct fwd) + (int)sizeof(unsigned long);
}
