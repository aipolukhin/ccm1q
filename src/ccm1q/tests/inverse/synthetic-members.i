union u { int i; unsigned b : 4; char c[3]; } uu;
struct packed { unsigned a : 3; int : 2; unsigned b : 5; int : 0; unsigned c : 7; char tail; } pk;
struct outer { struct { int x, y; } point; union { long l; short s[2]; } either; int arr[2][3]; } ob;
struct node { struct node *next; int value; } list;
enum mode { m0, m1 } ;
struct with_enum { enum mode m : 2; unsigned flags : 6; } we;
int f(void)
{
  struct local { char c; long l; } lc;
  lc.c = 1;
  return pk.a + pk.b + pk.c + uu.b + ob.point.y + list.value + lc.c + we.flags;
}
