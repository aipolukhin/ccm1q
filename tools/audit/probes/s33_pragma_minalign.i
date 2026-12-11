#pragma minalign(2)
struct a { char c; int i; } sa;
char c1;
long l1;
#pragma minalign(4)
struct b { char c; short s; } sb;
char c2;
#pragma minalign()
struct c { char c; long l; } sc;
#pragma minalign(1)
char c3;
short s3;
