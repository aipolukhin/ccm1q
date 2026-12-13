#include "compiler_abi.h"
#include "scanner_tokens.h"

int next_token(void);
int unget_token(void);
int accept_left_brace(void)
{
  if ( next_token() == TOKEN_LEFT_BRACE )
    return 1;
  unget_token();
  return 0;
}
