/* Decode a binary64 value into the internal floating-point record. */
#include "compiler_abi.h"
int __cdecl ccm_decode_fp(int record, int words);

int __cdecl ccm_decode_fp(int record, int words)
{
  int result;

  if ( *(char *)(words + 3) >= 0 )
    *(unsigned int *)(record + 12) &= ~1u;
  else
    *(unsigned int *)(record + 12) |= 1u;
  *(unsigned short *)(record + 8) = (*(unsigned int *)words >> 20) & 0x7FF;
  *(unsigned int *)record = (*(unsigned int *)(words + 4) >> 21) & 0x7FFF | ((*(unsigned int *)words & 0xFFFFF) << 11);
  *(unsigned int *)(record + 4) = *(unsigned int *)(words + 4) << 11;
  *(unsigned int *)(record + 12) &= ~2u;
  *(unsigned int *)(record + 12) &= 0xFFFFFFF3;
  if ( *(unsigned short *)(record + 8) == 2047 )
  {
    if ( *(unsigned int *)record || *(unsigned int *)(record + 4) )
    {
      if ( (*(unsigned char *)(record + 3) & 0x40) != 0 )
        result = *(unsigned int *)(record + 12) & 0xFFFFFFF3 | 4;
      else
        result = *(unsigned int *)(record + 12) & 0xFFFFFFF3 | 8;
      *(unsigned int *)(record + 12) = result;
    }
    else
    {
      result = *(unsigned int *)(record + 12) | 2;
      *(unsigned int *)(record + 12) = result;
    }
  }
  else if ( *(unsigned short *)(record + 8) )
  {
    *(unsigned int *)record |= 0x80000000;
    result = *(short *)(record + 8) - 1023;
    *(unsigned short *)(record + 8) = result;
  }
  else if ( *(unsigned int *)record || (result = record, *(unsigned int *)(record + 4)) )
  {
    result = record;
    *(unsigned short *)(record + 8) = -1022;
  }
  return result;
}
