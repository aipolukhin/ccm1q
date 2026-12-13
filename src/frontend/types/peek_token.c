#include "compiler_abi.h"

int next_token(void);
int unget_token(void);
int peek_token(void)
{
  int peeked_kind;

  peeked_kind = next_token();
  unget_token();
  return peeked_kind;
}
