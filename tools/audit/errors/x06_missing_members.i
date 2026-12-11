struct pair { int a; int b; } v;
union cell { long l; char c[4]; } u;
int f(void) { return v.c; }
int g(struct pair *p) { return p->d; }
long h(void) { return u.x; }
