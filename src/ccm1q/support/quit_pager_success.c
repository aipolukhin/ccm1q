/* Default handler for quitting an interactive listing. */
#include "compiler_abi.h"
extern void __noreturn fatal_exit(int);
void __noreturn quit_pager_success(void);

void __noreturn quit_pager_success(void)
{
    fatal_exit(0);
}
