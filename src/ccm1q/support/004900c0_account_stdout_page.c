/* 004900c0. Account for text printed to stdout without checking stderr. */
#include "ccm1q_raw.h"
extern int account_pager_output(const char *, int, int) __asm__("FUN_004900dd");
int account_stdout_page(const char *text, int additional_lines) __asm__("FUN_004900c0");

int account_stdout_page(const char *text, int additional_lines)
{
    return account_pager_output(text, additional_lines, 0);
}
