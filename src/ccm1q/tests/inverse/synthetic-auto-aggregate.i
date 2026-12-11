extern void use(void *);
char g;
void a1(void) { char s[7] = "abcdef"; use(s); }
void a2(void) { unsigned char u[2] = {86, 162}; use(u); }
void a3(void) { unsigned char t[3] = {1, 2, 255}; use(t); }
void a4(void) { char d[4] = {'N', 'E', -1, 'W'}; use(d); }
void a5(void) { short h[3] = {-2, 300, 7}; use(h); }
void a6(void) { int w[4] = {1, -70000, 3}; use(w); }
void a7(void) { unsigned long l[2] = {4000000000u, 5}; use(l); }
void a8(void) { char big[20] = "abc"; use(big); }
void a9(int k) { unsigned char m[2][3] = {{1, 2, 3}, {4, 5, 6}}; use(m[k]); }
void a10(void) { struct p { int x, y; } q = {4, 5}; use(&q); }
void a11(void) { char d[4] = "xyz"; g = d[1]; }
void a12(void) { char s[9] = "a\tb\001\377z"; use(s); }
