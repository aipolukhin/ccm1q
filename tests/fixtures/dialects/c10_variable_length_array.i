extern int consume(int *);
int use(int count)
{
    int values[count];
    values[0] = count;
    return consume(values);
}
