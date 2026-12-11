/* 0044a983 close_initializer_braces (READ: for an open brace an optional ',' then a '}' (40), else "too many initializers") */
#include "ccm1q_raw.h"
extern int unget_token() __asm__("FUN_0041a869");
extern int next_token() __asm__("FUN_0041a750");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_too_many_initializers[] __asm__("s_too_many_initializers_004a7408");
void __cdecl close_initializer_braces(int open_brace) __asm__("FUN_0044a983");

void __cdecl close_initializer_braces(int open_brace)
{
  if ( open_brace )
  {
    if ( next_token() != 44 )
      unget_token();
    if ( next_token() != 40 )
    {
      unget_token();
      ccm_raw_template_message(str_too_many_initializers);
    }
  }
}
