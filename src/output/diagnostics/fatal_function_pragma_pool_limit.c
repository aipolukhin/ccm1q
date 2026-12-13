#include "compiler_abi.h"

extern char report_fatal_error(char *message);
void fatal_function_pragma_pool_limit(void)
{
    report_fatal_error("too many function pragmas");
}
