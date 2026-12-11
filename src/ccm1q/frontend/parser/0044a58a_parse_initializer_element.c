/* 0044a58a parse_initializer_element (READ: an initializer's value: '{' value [','] '}' or '{}' (make_int_constant 0) or a bare value; parse_nested from priority 3 (2 and a full expression begun in the dialect); expect_token 40) */
#include "ccm1q_raw.h"
extern int cxx_begin_full_expression(void) __asm__("FUN_0043bdeb");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int next_token() __asm__("FUN_0041a750");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern _BYTE *__cdecl parse_nested(int a1, int a2) __asm__("FUN_00440ca1");
extern int unget_token() __asm__("FUN_0041a869");
extern int peek_token() __asm__("FUN_0041a8b7");
extern _DWORD __cdecl expect_token(int) __asm__("FUN_0045519a");
_BYTE *parse_initializer_element() __asm__("FUN_0044a58a");

_BYTE *parse_initializer_element()
{
  int minimum_priority; // [esp+Ch] [ebp-Ch]
  _BYTE *element; // [esp+10h] [ebp-8h]
  int token; // [esp+14h] [ebp-4h]

  minimum_priority = 3;
  if ( opt_50_dialect )
  {
    minimum_priority = 2;
    cxx_begin_full_expression();
  }
  token = next_token();
  if ( token == 39 )
  {
    if ( peek_token() == 40 )
    {
      element = (_BYTE *)make_int_constant(0);
    }
    else
    {
      element = parse_nested(minimum_priority, 0);
      if ( next_token() != 44 )
        unget_token();
    }
    expect_token(40);
  }
  else
  {
    unget_token();
    if ( token == 40 )
      return (_BYTE *)make_int_constant(0);
    else
      return parse_nested(minimum_priority, 0);
  }
  return element;
}
