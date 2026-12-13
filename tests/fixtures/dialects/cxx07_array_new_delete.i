extern void mark(int);
struct Item {
    Item();
    ~Item();
    int slot;
};
Item::Item() : slot(4) { mark(slot); }
Item::~Item() { mark(-slot); }
int use(unsigned count)
{
    Item *data = new Item[count];
    int value = data[0].slot;
    delete [] data;
    return value;
}
