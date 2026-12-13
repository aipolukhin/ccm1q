/* Default handler for quitting an interactive listing. */
#include "compiler_abi.h"
extern _Noreturn void fatal_exit(int);
_Noreturn void quit_pager_success(void)
{
    fatal_exit(0);
}
