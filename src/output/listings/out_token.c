#include "compiler_abi.h"
#include "driver_diagnostics.h"

void out_token(unsigned int *token)
{
    (void)token;
    report_internal_error("out_token");
}
