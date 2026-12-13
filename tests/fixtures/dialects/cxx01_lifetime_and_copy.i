extern void log_value(int);
struct Value {
    Value(int);
    Value(const Value &);
    ~Value();
    int number;
};
Value::Value(int n) : number(n) { log_value(number); }
Value::Value(const Value &v) : number(v.number) { log_value(number + 1); }
Value::~Value() { log_value(number - 1); }
int use(int n)
{
    Value first(n);
    Value second(first);
    return second.number;
}
