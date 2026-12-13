struct Pair { int left, right; };
struct Pair pair = { .right = 5, .left = 3 };
int use(void) { return pair.right; }
