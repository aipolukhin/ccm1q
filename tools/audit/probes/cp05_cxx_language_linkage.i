extern "\103" int api(int a) { return a + 1; }
extern "C++" { int helper(int a) { return a + 2; } }
extern "12345678" int other(int a) { return a; }
int use(int a) { return api(helper(other(a))); }
