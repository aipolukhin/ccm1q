/* 0049528f. Send each byte of a pager string to the current sink. */
#include "ccm1q_raw.h"
extern int write_pager_byte(int) __asm__("FUN_00495250");
int write_pager_string(const char *text) __asm__("FUN_0049528f");

int write_pager_string(const char *text)
{
    while (*text)
        write_pager_byte(*text++);
    return 0;
}
