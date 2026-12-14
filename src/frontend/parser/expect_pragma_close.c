#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "driver_diagnostics.h"
#include "scanner_tokens.h"

extern char str_extra_tokens_on_pragma_line[];
extern char str_invalid_pragma_argument[];
short expect_pragma_close(void)
{
  short close_code;
  short end_code;
  SdsTokenBuffer close_token;

  close_code = ccm_scan_token(&close_token.token, SCANNER_DIRECTIVE);
  if ( close_code == TOKEN_RIGHT_PAREN )
  {
    end_code = ccm_scan_token(&close_token.token, SCANNER_DIRECTIVE);
    if ( end_code != TOKEN_LINE_BREAK )
      ccm_raw_template_message(str_extra_tokens_on_pragma_line);
    return end_code;
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
    return close_code;
  }
}
