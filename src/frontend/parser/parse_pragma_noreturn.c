#include "compiler_abi.h"
#include "scanner_tokens.h"

short expect_pragma_open(void);
short ccm_scan_token(unsigned int *, int);
unsigned int copy_token_text(unsigned int *, char *, int);
int add_name_to_list(char *Source);
unsigned int push_back_token(unsigned int *);
short expect_pragma_close(void);
short parse_pragma_noreturn(void)
{
  short status;
  unsigned int token[14];
  char name[256];

  status = expect_pragma_open();
  if ( status )
    return status;
  do
  {
    if ( ccm_scan_token(token, SCANNER_DIRECTIVE) != TOKEN_IDENTIFIER )
      break;
    copy_token_text(token, name, 256);
    add_name_to_list(name);
  }
  while ( ccm_scan_token(token, SCANNER_DIRECTIVE) == TOKEN_COMMA );
  push_back_token(token);
  return expect_pragma_close();
}
