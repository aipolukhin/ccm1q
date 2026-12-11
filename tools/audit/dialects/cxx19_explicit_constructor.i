struct Value { explicit Value(int); int member; };
Value::Value(int n) : member(n) {}
int use(int n) { Value object(n); return object.member; }
