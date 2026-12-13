#include "compiler_abi.h"
extern int next_token();
extern int unget_token();
int peek_token();

int peek_token()
{
  int peeked_kind;

  peeked_kind = next_token();
  unget_token();
  return peeked_kind;
}
