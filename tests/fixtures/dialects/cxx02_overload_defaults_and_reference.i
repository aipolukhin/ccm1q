int select(int &value, int delta = 2) { return value += delta; }
long select(long value) { return value - 1; }
long use(int &number, long large) { return select(number) + select(large); }
