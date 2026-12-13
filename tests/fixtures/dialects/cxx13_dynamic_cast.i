struct Base { virtual void anchor(); };
struct Derived : Base { int value; };
int use(Base *base)
{
    Derived *derived = dynamic_cast<Derived *>(base);
    return derived ? derived->value : -1;
}
