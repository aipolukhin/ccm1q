#include "compiler_abi.h"
#include "scanner_tokens.h"
extern int unget_token();
extern int next_token();
extern int ccm_raw_template_message(char *Source);
extern char str_too_many_initializers[];
void close_initializer_braces(int open_brace)
{
  if ( open_brace )
  {
    if ( next_token() != TOKEN_COMMA )
      unget_token();
    if ( next_token() != TOKEN_RIGHT_BRACE )
    {
      unget_token();
      ccm_raw_template_message(str_too_many_initializers);
    }
  }
}
