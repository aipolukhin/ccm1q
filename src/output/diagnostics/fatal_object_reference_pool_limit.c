#include "compiler_abi.h"
#include "driver_diagnostics.h"

void fatal_object_reference_pool_limit(void)
{
    report_fatal_error("too many objrefs");
}
