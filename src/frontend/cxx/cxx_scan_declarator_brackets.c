/* Distinguishes an empty bracket pair, an accepted bracketed form and a delimiter or expression that invalidates the declarator lookahead. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
extern int next_token();
extern int __cdecl cxx_read_type_start(int *token_in_out);
int __cdecl cxx_scan_declarator_brackets(void);

int __cdecl cxx_scan_declarator_brackets(void)
{
  int token_in_out;

  token_in_out = next_token();
  if ( token_in_out == TOKEN_RIGHT_BRACKET )
    return -1;
  while ( token_in_out == TOKEN_LEFT_PAREN )
    token_in_out = next_token();
  if ( token_in_out != TOKEN_IDENTIFIER && token_in_out != TOKEN_NUMBER_TEXT )
    return 0;
  if ( token_in_out == TOKEN_IDENTIFIER )
  {
    cxx_read_type_start(&token_in_out);
    if ( token_in_out != TOKEN_IDENTIFIER )
      return 0;
  }
  token_in_out = next_token();
  if ( token_in_out == TOKEN_LEFT_PAREN )
    return 0;
  while ( token_in_out != TOKEN_RIGHT_BRACKET )
  {
    if ( token_in_out == TOKEN_END_OF_FILE )
      return 0;
    token_in_out = next_token();
  }
  return 1;
}
