int printf(const char *format, ...);
int vsum(int count, ...);
void none(void);
int regs(register int a, register char *b, int c);
int unnamed(int, char *, long);
typedef int (*callback)(int, ...);
int use(callback cb, int (*fp)(void), struct tag { int x; } *p)
{
  none();
  return cb(1, 2, 3) + fp() + regs(1, "x", 2) + vsum(2, 3, 4) + p->x;
}
