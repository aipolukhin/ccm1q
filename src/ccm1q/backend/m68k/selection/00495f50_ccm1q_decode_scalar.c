/* 00495f50. Decode a binary32 value into the internal floating-point record, including infinity
 * and NaN flags. */
#include "ccm1q_raw.h"
int __cdecl ccm1q_decode_scalar(int record, int words) __asm__("FUN_00495f50");

int __cdecl ccm1q_decode_scalar(int record, int words)
{
  int result; // eax

  if ( *(char *)(words + 3) >= 0 )
    *(_DWORD *)(record + 12) &= ~1u;
  else
    *(_DWORD *)(record + 12) |= 1u;
  *(_WORD *)(record + 8) = (unsigned __int8)(*(_DWORD *)words >> 23);
  *(_DWORD *)record = (*(_DWORD *)words & 0x7FFFFF) << 8;
  *(_DWORD *)(record + 12) &= ~2u;
  *(_DWORD *)(record + 12) &= 0xFFFFFFF3;
  if ( *(_WORD *)(record + 8) == 255 )
  {
    if ( *(_DWORD *)record )
    {
      if ( (*(_BYTE *)(record + 3) & 0x40) != 0 )
        result = *(_DWORD *)(record + 12) & 0xFFFFFFF3 | 4;
      else
        result = *(_DWORD *)(record + 12) & 0xFFFFFFF3 | 8;
      *(_DWORD *)(record + 12) = result;
    }
    else
    {
      result = *(_DWORD *)(record + 12) | 2;
      *(_DWORD *)(record + 12) = result;
    }
  }
  else if ( *(_WORD *)(record + 8) )
  {
    *(_DWORD *)record |= 0x80000000;
    result = *(__int16 *)(record + 8) - 127;
    *(_WORD *)(record + 8) = result;
  }
  else
  {
    result = record;
    if ( *(_DWORD *)record )
    {
      result = record;
      *(_WORD *)(record + 8) = -126;
    }
  }
  return result;
}
