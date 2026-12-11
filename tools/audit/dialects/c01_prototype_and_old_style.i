int adjust(short, double);
int adjust(n, x)
short n;
double x;
{
    return n + (int)x;
}
int use(short n, float x) { return adjust(n, x); }
