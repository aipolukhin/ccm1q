struct Base {
    virtual int read() const = 0;
    virtual ~Base();
};
Base::~Base() {}
struct Derived : Base {
    int read() const;
    int value;
};
int Derived::read() const { return value; }
int use(Base *obj) { int value = obj->read(); delete obj; return value; }
