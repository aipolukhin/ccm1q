#include "compiler_abi.h"
#include "scanner_tokens.h"
extern unsigned int __cdecl ccm_scan_token(unsigned char *, int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_missing_parenthesis[];
short expect_pragma_open();

short expect_pragma_open()
{
  short open_code;
  unsigned char open_token[56];

  open_code = ccm_scan_token(open_token, SCANNER_DIRECTIVE);
  if ( open_code == TOKEN_LEFT_PAREN )
    return 0;
  ccm_raw_template_message(str_missing_parenthesis);
  return open_code;
}
