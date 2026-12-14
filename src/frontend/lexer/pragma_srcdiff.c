#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "driver_diagnostics.h"
#include "scanner_tokens.h"

short scan_signed_decimal(unsigned int *);
extern int listing_line_offset;
extern char str_invalid_pragma_srcdiff[];
short pragma_srcdiff(void)
{
  short end_code;
  short token_code;
  SdsTokenBuffer line_end_token;

  token_code = scan_signed_decimal((unsigned int *)&listing_line_offset);
  if ( token_code != TOKEN_NUMBER_TEXT || (end_code = ccm_scan_token(&line_end_token.token, SCANNER_DIRECTIVE), token_code = end_code, end_code != TOKEN_LINE_BREAK) )
  {
    ccm_raw_template_message(str_invalid_pragma_srcdiff);
    return token_code;
  }
  return end_code;
}
