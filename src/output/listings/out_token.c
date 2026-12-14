#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "driver_diagnostics.h"

void out_token(const SdsScannedTokenText *token)
{
    (void)token;
    report_internal_error("out_token");
}
