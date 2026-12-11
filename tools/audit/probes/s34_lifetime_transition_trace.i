int sum_nonzero(int *values, int count)
{
    int sum = 0;
    while (count > 0) {
        if (*values)
            sum += *values;
        ++values;
        --count;
    }
    return sum;
}
