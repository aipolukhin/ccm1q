struct Item { int x; int get() const; };
int Item::get() const { return x; }
int use(const Item &obj, int Item::*field, int (Item::*method)() const)
{
    return obj.*field + (obj.*method)();
}
int call(const Item &obj) { return use(obj, &Item::x, &Item::get); }
