/* 00494d60. Decode a binary64 value into the internal floating-point record. */
#include "ccm1q_raw.h"
int __cdecl ccm_decode_fp(int record, int words) __asm__("FUN_00494d60");

int __cdecl ccm_decode_fp(int record, int words)
{
  int result; // eax

  if ( *(char *)(words + 3) >= 0 )
    *(_DWORD *)(record + 12) &= ~1u;
  else
    *(_DWORD *)(record + 12) |= 1u;
  *(_WORD *)(record + 8) = (*(_DWORD *)words >> 20) & 0x7FF;
  *(_DWORD *)record = (*(_DWORD *)(words + 4) >> 21) & 0x7FFF | ((*(_DWORD *)words & 0xFFFFF) << 11);
  *(_DWORD *)(record + 4) = *(_DWORD *)(words + 4) << 11;
  *(_DWORD *)(record + 12) &= ~2u;
  *(_DWORD *)(record + 12) &= 0xFFFFFFF3;
  if ( *(_WORD *)(record + 8) == 2047 )
  {
    if ( *(_DWORD *)record || *(_DWORD *)(record + 4) )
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
    result = *(__int16 *)(record + 8) - 1023;
    *(_WORD *)(record + 8) = result;
  }
  else if ( *(_DWORD *)record || (result = record, *(_DWORD *)(record + 4)) )
  {
    result = record;
    *(_WORD *)(record + 8) = -1022;
  }
  return result;
}
