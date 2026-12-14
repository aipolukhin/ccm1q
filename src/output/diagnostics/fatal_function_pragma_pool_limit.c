#include "compiler_abi.h"
#include "driver_diagnostics.h"

void fatal_function_pragma_pool_limit(void)
{
    report_fatal_error("too many function pragmas");
}
