int proto(int x);
static int s1(int a) { int unused; return a; }
int proto(int x) { int unused2; return x; }
int fresh(int y) { return y + 1; }
int main() { return fresh(0); }
