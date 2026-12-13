/* Send each byte of a pager string to the current sink. */
#include "compiler_abi.h"

int write_pager_byte(int);
int write_pager_string(const char *text)
{
    while (*text)
        write_pager_byte(*text++);
    return 0;
}
