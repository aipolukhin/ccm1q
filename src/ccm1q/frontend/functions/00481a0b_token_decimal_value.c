/* 00481a0b token_decimal_value (READ: the token text (+0x10 and the +0x0c cells' text) read as decimal digits (ctype digit, ccm_digit_values) up to the limit, else 0) */
#include "ccm1q_raw.h"
extern int lib_mb_cur_max __asm__("DAT_004b651c");
extern _UNKNOWN *lib_pctype __asm__("PTR_DAT_004b6310");
extern int __cdecl lib_isctype(int C, int Type) __asm__("__isctype");
extern char ccm_digit_values[256] __asm__("DAT_004becc0");
unsigned int __cdecl token_decimal_value(int token_address, unsigned int limit) __asm__("FUN_00481a0b");

unsigned int __cdecl token_decimal_value(int token_address, unsigned int limit)
{
  int digit; // [esp+Ch] [ebp-18h]
  _DWORD *continuation; // [esp+14h] [ebp-10h]
  _DWORD *next_continuation; // [esp+18h] [ebp-Ch]
  _BYTE *text; // [esp+1Ch] [ebp-8h]
  unsigned int value; // [esp+20h] [ebp-4h]

  text = (_BYTE *)(token_address + 16);
  value = 0;
  next_continuation = *(_DWORD **)(token_address + 12);
  while ( 1 )
  {
    if ( !*text && !next_continuation )
      return value;
    if ( !*text )
    {
      continuation = next_continuation;
      next_continuation = (_DWORD *)*next_continuation;
      text = continuation + 1;
    }
    if ( (unsigned int)(char)*text >= 0x80 )
      break;
    if ( !(lib_mb_cur_max <= 1 ? *((_WORD *)lib_pctype + (char)*text) & 4 : lib_isctype((char)*text, 4)) )
      break;
    digit = (unsigned int)(char)*text < 0xFF ? (unsigned __int8)ccm_digit_values[(char)*text] : 100;
    value = digit + 10 * value;
    if ( value > limit )
      break;
    ++text;
  }
  return 0;
}
