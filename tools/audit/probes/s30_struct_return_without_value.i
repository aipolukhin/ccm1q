struct pair { int a, b; };
union cell { long l; char c[4]; };
struct pair make(int x) { struct pair p; p.a = x; p.b = -x; if (x > 0) return p; return; }
struct pair none(void) { return; }
union cell fall_off(int x) { union cell u; u.l = x; if (x) return u; }
struct pair loop(int n) { struct pair p; p.a = 0; p.b = 0; while (n--) { if (n == 3) return; p.a += n; } return p; }
