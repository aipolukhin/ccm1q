#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "driver_diagnostics.h"
#include "scanner_tokens.h"

extern char str_missing_parenthesis[];
short expect_pragma_open(void)
{
  short open_code;
  SdsTokenBuffer open_token;

  open_code = ccm_scan_token(&open_token.token, SCANNER_DIRECTIVE);
  if ( open_code == TOKEN_LEFT_PAREN )
    return 0;
  ccm_raw_template_message(str_missing_parenthesis);
  return open_code;
}
