struct Item { Item(); ~Item(); Item &operator=(const Item &); int x; };
union Data { Item item; long raw; };
