/* 0041a8b7 peek_token (READ: the next token read and pushed back) */
#include "ccm1q_raw.h"
extern int next_token() __asm__("FUN_0041a750");
extern int unget_token() __asm__("FUN_0041a869");
int peek_token() __asm__("FUN_0041a8b7");

int peek_token()
{
  int peeked_kind; // [esp+Ch] [ebp-4h]

  peeked_kind = next_token();
  unget_token();
  return peeked_kind;
}
