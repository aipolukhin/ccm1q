class Record {
public:
    int value;
};

void destroy(Record *p) { p->~Record(); }

typedef int Number;
void destroy_number(Number *p) { p->Number::~Number(); }
