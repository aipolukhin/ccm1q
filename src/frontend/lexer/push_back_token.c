#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "driver_diagnostics.h"

extern char str_ptokpush[];
extern int token_pushed_back;
extern int diagnostic_position;
extern int previous_token_line;

void push_back_token(const SdsScannedTokenText *token)
{
  if ( token_pushed_back )
    report_internal_error(str_ptokpush);
  ccm_copy_bytes_forward(pushed_back_token, token, SCANNER_TOKEN_BYTES);
  token_pushed_back = 1;
  diagnostic_position = previous_token_line;
}
