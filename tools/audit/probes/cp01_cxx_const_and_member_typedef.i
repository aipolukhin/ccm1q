const int bound = 7;
int values[bound];

typedef int Method(int);
class Converter {
public:
    Method step;
};

int Converter::step(int n) { return n + bound; }
