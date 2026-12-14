#include "compiler_abi.h"
#include "driver_diagnostics.h"

void fatal_tail_merge_pool_limit(void)
{
    report_fatal_error("too many tail merges");
}
