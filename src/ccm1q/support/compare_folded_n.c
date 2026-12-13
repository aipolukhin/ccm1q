/* Compare a bounded prefix with ASCII folding and signed character ordering. */
#include "compiler_abi.h"

extern int __cdecl ascii_lower(int character);
int __cdecl compare_folded_n(unsigned char *left, char *right, int count);

/* O(n) time for at most n compared characters and O(1) extra space. */
int __cdecl compare_folded_n(unsigned char *left, char *right, int count)
{
    while (count--)
    {
        int left_folded = ascii_lower((signed char)*left);
        int right_folded = ascii_lower((signed char)*right);
        int difference = left_folded - right_folded;
        if (difference || !*left)
            return difference;
        ++left;
        ++right;
    }
    return 0;
}
