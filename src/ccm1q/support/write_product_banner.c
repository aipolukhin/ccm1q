/* Print the product name and vendor banner. */
#include "compiler_abi.h"
extern int account_stdout_page(const char *, int);
extern int write_single_pager_format(const char *, const char *);
extern const char product_banner[];
int write_product_banner(const char *product_name);

int write_product_banner(const char *product_name)
{
    account_stdout_page(product_banner, 0);
    return write_single_pager_format(product_banner, product_name);
}
