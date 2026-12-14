#include "compiler_abi.h"
#include "driver_diagnostics.h"

void fatal_action_part_pool_limit(void)
{
    report_fatal_error("too many action parts");
}
