extern void leave(int);
struct Guard { ~Guard(); };
Guard::~Guard() { leave(1); }
int use(int n)
{
    try {
        Guard guard;
        if (n) throw n;
        return 0;
    } catch (int value) {
        return value;
    }
}
