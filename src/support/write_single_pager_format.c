/* Pager format entry for a string with one substitution. */
#include "compiler_abi.h"
extern int write_pager_format(const char *, const char *, const char *);
int write_single_pager_format(const char *format, const char *value);

int write_single_pager_format(const char *format, const char *value)
{
    return write_pager_format(format, value, 0);
}
