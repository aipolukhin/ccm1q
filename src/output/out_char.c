#include "compiler_abi.h"
#include "driver_diagnostics.h"

void out_char(int character)
{
    (void)character;
    report_internal_error("out_char");
}
