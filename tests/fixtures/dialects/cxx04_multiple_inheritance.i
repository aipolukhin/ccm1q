struct Left { virtual int read(); int left; };
struct Right { virtual int read(); int right; };
struct Both : Left, Right { int read(); };
int Left::read() { return left; }
int Right::read() { return right; }
int Both::read() { return left + right; }
int use(Both *obj) { Right *right = obj; return right->read(); }
