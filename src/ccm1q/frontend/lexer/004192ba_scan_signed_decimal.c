/* 004192ba scan_signed_decimal (READ: a number token (60) after an optional + (3) or - (4), scanned in mode 2: its decimal value (negated after -) into the word; the value the last token code) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl ccm_scan_token(_BYTE *, int) __asm__("FUN_0046c252");
extern _DWORD __cdecl token_decimal_value(_BYTE *, int) __asm__("FUN_00481a0b");
__int16 __cdecl scan_signed_decimal(_DWORD *value_word) __asm__("FUN_004192ba");

__int16 __cdecl scan_signed_decimal(_DWORD *value_word)
{
  __int16 result; // ax
  __int16 token_code; // [esp+Ch] [ebp-40h]
  int negative; // [esp+10h] [ebp-3Ch]
  _BYTE token[56]; // [esp+14h] [ebp-38h] BYREF

  negative = 0;
  result = ccm_scan_token(token, 2);
  token_code = result;
  if ( result != 60 )
  {
    if ( result == 4 )
    {
      negative = 1;
    }
    else if ( result != 3 )
    {
      return result;
    }
    token_code = ccm_scan_token(token, 2);
  }
  if ( token_code != 60 )
    return token_code;
  *value_word = token_decimal_value(token, 0x7FFFFFFF);
  if ( negative )
    *value_word = -*value_word;
  return token_code;
}
