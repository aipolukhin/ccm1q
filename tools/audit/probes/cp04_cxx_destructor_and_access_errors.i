typedef int Number;
typedef unsigned int Other;
void destroy_number(Number *p) { p->Number::~Other(); }

class Base {
public:
    int inspect();
protected:
    int inspect(int);
};

class Derived : public Base {
public:
    Base::inspect;
};
