#include "compiler_abi.h"

int next_token();
int unget_token();
int peek_token()
{
  int peeked_kind;

  peeked_kind = next_token();
  unget_token();
  return peeked_kind;
}
