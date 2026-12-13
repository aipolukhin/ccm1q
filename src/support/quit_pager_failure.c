/* Exit handler for terminating the listing with an error. */
#include "compiler_abi.h"
extern void __noreturn fatal_exit(int);
void __noreturn quit_pager_failure(void);

void __noreturn quit_pager_failure(void)
{
    fatal_exit(1);
}
