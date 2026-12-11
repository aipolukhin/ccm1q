extern double fabs(double);
extern double atof(const char *);
struct pt { int x, y; };
extern struct pt mk(void);
double t, dc;
char *s;
int r;
void c1(void) { if (fabs(t) >= dc) r = 1; }
void c2(void) { if (atof(s) < 1.5) r = 2; }
void c3(void) { if (fabs(t) + 1.0 > dc) r = 3; }
void c4(void) { if (mk().y == 4) r = 4; }
void c5(void) { while (fabs(t) > dc) t /= 2.0; }
void c6(void) { if (fabs(t) > dc) { if (fabs(dc) < 2.0) r = 6; } }
void c7(void) { if (r > 3) r = 7; }
