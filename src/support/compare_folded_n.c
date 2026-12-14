/* Compare a bounded prefix with ASCII folding and signed character ordering. */
#include "ascii_text.h"


/* O(n) time for at most n compared characters and O(1) extra space. */
int compare_folded_n(const char *left, const char *right, int count)
{
    while (count--)
    {
        int left_folded = ascii_lower(*left);
        int right_folded = ascii_lower(*right);
        int difference = left_folded - right_folded;
        if (difference || !*left)
            return difference;
        ++left;
        ++right;
    }
    return 0;
}
