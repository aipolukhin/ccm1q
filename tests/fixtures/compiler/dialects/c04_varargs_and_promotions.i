extern int collect(const char *, ...);
int use(signed char small, unsigned short word, float fraction)
{
    return collect("args", small, word, fraction);
}
