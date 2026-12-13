/* Exit handler for terminating the listing with an error. */
#include "compiler_abi.h"
extern _Noreturn void fatal_exit(int);
_Noreturn void quit_pager_failure(void)
{
    fatal_exit(1);
}
