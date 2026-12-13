#include "compiler_abi.h"
#include "scanner_tokens.h"
extern unsigned int __cdecl ccm_scan_token(unsigned char *, int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_extra_tokens_on_pragma_line[];
extern char str_invalid_pragma_argument[];
short expect_pragma_close();

short expect_pragma_close()
{
  short close_code;
  short end_code;
  unsigned char close_token[56];

  close_code = ccm_scan_token(close_token, SCANNER_DIRECTIVE);
  if ( close_code == TOKEN_RIGHT_PAREN )
  {
    end_code = ccm_scan_token(close_token, SCANNER_DIRECTIVE);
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
