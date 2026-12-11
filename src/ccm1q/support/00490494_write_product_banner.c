/* 00490494. Print the product name and vendor banner. */
#include "ccm1q_raw.h"
extern int account_stdout_page(const char *, int) __asm__("FUN_004900c0");
extern int write_single_pager_format(const char *, const char *) __asm__("FUN_0049042c");
extern const char product_banner[] __asm__("s_%s_from_Software_Development_Sys_004b5660");
int write_product_banner(const char *product_name) __asm__("FUN_00490494");

int write_product_banner(const char *product_name)
{
    account_stdout_page(product_banner, 0);
    return write_single_pager_format(product_banner, product_name);
}
