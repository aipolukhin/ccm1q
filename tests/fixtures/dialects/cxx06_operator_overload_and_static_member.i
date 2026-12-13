struct Counter {
    static int changes;
    int value;
    Counter &operator+=(const Counter &other);
};
int Counter::changes = 0;
Counter &Counter::operator+=(const Counter &other)
{
    ++changes;
    value += other.value;
    return *this;
}
int use(Counter &value, const Counter &other) { return (value += other).value; }
