extern int step(int);
struct Value { Value(int); ~Value(); int item; };
Value::Value(int n) : item(step(n)) {}
Value::~Value() { step(-item); }
int use(int n)
{
    const Value &saved = Value(n);
    return saved.item;
}
