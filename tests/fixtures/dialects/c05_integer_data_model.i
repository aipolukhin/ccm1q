unsigned long widths(void)
{
    return sizeof(char) + 10 * sizeof(short) + 100 * sizeof(int)
        + 1000 * sizeof(long) + 10000 * sizeof(void *);
}
unsigned long mix(unsigned int first, int second)
{
    return first < second ? first + 1UL : (unsigned long)second;
}
