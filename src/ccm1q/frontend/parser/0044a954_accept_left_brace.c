/* 0044a954 accept_left_brace (READ: a next token '{' (39) gives 1, another is pushed back and gives 0) */
#include "ccm1q_raw.h"
extern int next_token() __asm__("FUN_0041a750");
extern int unget_token() __asm__("FUN_0041a869");
int accept_left_brace() __asm__("FUN_0044a954");

int accept_left_brace()
{
  if ( next_token() == 39 )
    return 1;
  unget_token();
  return 0;
}
