#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "scanner_tokens.h"

short expect_pragma_open(void);
short ccm_scan_token(unsigned int *, int);
unsigned int push_back_token(unsigned int *);
int set_asm_symbol_delimiters(char *Str);
extern char empty_pragma_text[4];
int copy_string_token(SdsScannedTokenText *token, char *output, int capacity);
int ccm_raw_template_message(char *Source);
extern char str_invalid_pragma_argument[];
short expect_pragma_close(void);
short parse_pragma_asm_symbols(void)
{
  short token_code;
  short status;
  unsigned int token[14];
  char delimiters[256];

  status = expect_pragma_open();
  if ( status )
    return status;
  token_code = ccm_scan_token(token, SCANNER_DIRECTIVE);
  if ( token_code == TOKEN_RIGHT_PAREN )
  {
    push_back_token(token);
    set_asm_symbol_delimiters(empty_pragma_text);
  }
  else if ( token_code == TOKEN_STRING_LITERAL )
  {
    copy_string_token((SdsScannedTokenText *)token, (char *)delimiters, 256);
    if ( !set_asm_symbol_delimiters(delimiters) )
      ccm_raw_template_message(str_invalid_pragma_argument);
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
