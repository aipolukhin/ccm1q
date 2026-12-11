/* 00437059 initializer_follows (READ: the next token "=" (or, under opt_50, "(" or a pending initializer DAT_004bdc10)) */
#include "ccm1q_raw.h"
extern int peek_token() __asm__("FUN_0041a8b7");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int cxx_constructor_initializer __asm__("DAT_004bdc10");
int initializer_follows() __asm__("FUN_00437059");

int initializer_follows()
{
  int following_token; // [esp+Ch] [ebp-4h]

  if ( !opt_50_dialect )
    return peek_token() == 11;
  if ( cxx_constructor_initializer )
    return 1;
  following_token = peek_token();
  return following_token == 11 || following_token == 13;
}
