#include "compiler_abi.h"
#include "scanner_tokens.h"
extern short expect_pragma_open();
extern short __cdecl ccm_scan_token(unsigned int *, int);
extern unsigned int __cdecl push_back_token(unsigned int *);
extern unsigned int __cdecl set_stack_pop_drop_limit(unsigned int);
extern unsigned int __cdecl token_decimal_value(int, unsigned int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_pragma_argument[];
extern short expect_pragma_close();
short parse_pragma_stack_cleanup();

short parse_pragma_stack_cleanup()
{
  short token_code;
  unsigned int limit;
  short status;
  unsigned int token[14];

  status = expect_pragma_open();
  if ( status )
    return status;
  token_code = ccm_scan_token(token, SCANNER_DIRECTIVE);
  if ( token_code == TOKEN_RIGHT_PAREN )
  {
    push_back_token(token);
    set_stack_pop_drop_limit(0);
  }
  else if ( token_code == TOKEN_NUMBER_TEXT )
  {
    limit = token_decimal_value((int)token, 0x7FFFFFFFu);
    set_stack_pop_drop_limit(limit);
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
