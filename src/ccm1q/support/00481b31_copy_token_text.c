/* 00481b31 copy_token_text (READ: a token's text (its +0x10 characters, then the chained cells from +0x0c, each +4) copied into a buffer of a size (at most size - 1 characters, then a zero); the count copied. Restored in Phase 3.) */
#include "ccm1q_raw.h"
int __cdecl copy_token_text(int token, _BYTE *out_text, int capacity) __asm__("FUN_00481b31");

int __cdecl copy_token_text(int token, _BYTE *out_text, int capacity)
{
  _DWORD *cell; // [esp+Ch] [ebp-10h]
  _DWORD *next_cell; // [esp+10h] [ebp-Ch]
  int copied; // [esp+14h] [ebp-8h]
  _BYTE *text; // [esp+18h] [ebp-4h]
  int remaining; // [esp+2Ch] [ebp+10h]

  text = (_BYTE *)(token + 16);
  copied = 0;
  next_cell = *(_DWORD **)(token + 12);
  for ( remaining = capacity - 1; remaining > 0; --remaining )
  {
    while ( !*text && next_cell )
    {
      cell = next_cell;
      next_cell = (_DWORD *)*next_cell;
      text = cell + 1;
    }
    if ( !*text )
      break;
    *out_text++ = *text++;
    ++copied;
  }
  *out_text = 0;
  return copied;
}
