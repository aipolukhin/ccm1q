/* Account for text printed to stdout without checking stderr. */
#include "compiler_abi.h"
extern int account_pager_output(const char *, int, int);
int account_stdout_page(const char *text, int additional_lines);

int account_stdout_page(const char *text, int additional_lines)
{
    return account_pager_output(text, additional_lines, 0);
}
