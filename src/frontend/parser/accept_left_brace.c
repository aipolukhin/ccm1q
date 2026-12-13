#include "compiler_abi.h"
#include "scanner_tokens.h"

int next_token();
int unget_token();
int accept_left_brace()
{
  if ( next_token() == TOKEN_LEFT_BRACE )
    return 1;
  unget_token();
  return 0;
}
