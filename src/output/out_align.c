#include "compiler_abi.h"
#include "driver_diagnostics.h"

void out_align(int alignment)
{
    (void)alignment;
    report_internal_error("out_align");
}
