struct Item { int x; Item(); Item &operator=(const Item &); ~Item(); };
Item::Item() { x = 1; }
Item &Item::operator=(const Item &r) { x = r.x + 2; return *this; }
Item::~Item() { x = 0; }
struct Group { Item items[3]; };
int use(Group &dst, Group &src) { dst = src; return dst.items[1].x; }
