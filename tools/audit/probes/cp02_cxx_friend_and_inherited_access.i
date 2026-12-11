class Reader;
class Secret {
    int value;
    friend class Reader;
};

class Reader {
public:
    int read(Secret *s) { return s->value; }
};

class Base {
public:
    int inspect();
};

class Derived : private Base {
public:
    Base::inspect;
};

int check(Derived *d) { return d->inspect(); }
