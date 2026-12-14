#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "scanner_tokens.h"

short expect_pragma_open(void);
unsigned int copy_token_text(unsigned int *, char *, int);
int add_name_to_list(char *Source);
short expect_pragma_close(void);
short parse_pragma_noreturn(void)
{
  short status;
  SdsTokenBuffer token;
  char name[256];

  status = expect_pragma_open();
  if ( status )
    return status;
  do
  {
    if ( ccm_scan_token(&token.token, SCANNER_DIRECTIVE) != TOKEN_IDENTIFIER )
      break;
    copy_token_text(token.words, name, 256);
    add_name_to_list(name);
  }
  while ( ccm_scan_token(&token.token, SCANNER_DIRECTIVE) == TOKEN_COMMA );
  push_back_token(&token.token);
  return expect_pragma_close();
}
