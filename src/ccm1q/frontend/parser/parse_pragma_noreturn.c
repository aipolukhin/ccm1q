#include "compiler_abi.h"
#include "scanner_tokens.h"
extern short expect_pragma_open();
extern short __cdecl ccm_scan_token(unsigned int *, int);
extern unsigned int __cdecl copy_token_text(unsigned int *, char *, int);
extern int __cdecl add_name_to_list(char *Source);
extern unsigned int __cdecl push_back_token(unsigned int *);
extern short expect_pragma_close();
short parse_pragma_noreturn();

short parse_pragma_noreturn()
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
