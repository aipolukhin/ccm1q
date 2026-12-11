struct Base { virtual void anchor(); };
int use(Base &value) { return &typeid(value) == &typeid(Base); }
