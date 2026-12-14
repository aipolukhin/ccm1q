#include "compiler_abi.h"
#include "driver_diagnostics.h"

void fatal_expression_node_pool_limit(void)
{
    report_fatal_error("too many expression nodes");
}
