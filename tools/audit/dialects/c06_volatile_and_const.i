int observe(volatile int *port, const unsigned short *other)
{
    int first = *port;
    *port = (int)*other;
    return *port - first;
}
