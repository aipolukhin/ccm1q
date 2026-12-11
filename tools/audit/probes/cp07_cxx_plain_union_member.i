struct Item { int x; };
union Data { Item items[2]; long raw; };
int use(Data *p) { return p->items[1].x; }
