/* 0049042c. Pager format entry for a string with one substitution. */
#include "ccm1q_raw.h"
extern int write_pager_format(const char *, const char *, const char *) __asm__("FUN_004903b9");
int write_single_pager_format(const char *format, const char *value) __asm__("FUN_0049042c");

int write_single_pager_format(const char *format, const char *value)
{
    return write_pager_format(format, value, 0);
}
