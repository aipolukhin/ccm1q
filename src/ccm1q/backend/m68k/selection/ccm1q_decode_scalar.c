/* Decode a binary32 value into the internal floating-point record, including infinity
 * and NaN flags. */
#include "compiler_abi.h"
int __cdecl ccm1q_decode_scalar(int record, int words);

int __cdecl ccm1q_decode_scalar(int record, int words)
{
  int result;

  if ( *(char *)(words + 3) >= 0 )
    *(unsigned int *)(record + 12) &= ~1u;
  else
    *(unsigned int *)(record + 12) |= 1u;
  *(unsigned short *)(record + 8) = (unsigned char)(*(unsigned int *)words >> 23);
  *(unsigned int *)record = (*(unsigned int *)words & 0x7FFFFF) << 8;
  *(unsigned int *)(record + 12) &= ~2u;
  *(unsigned int *)(record + 12) &= 0xFFFFFFF3;
  if ( *(unsigned short *)(record + 8) == 255 )
  {
    if ( *(unsigned int *)record )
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
    result = *(short *)(record + 8) - 127;
    *(unsigned short *)(record + 8) = result;
  }
  else
  {
    result = record;
    if ( *(unsigned int *)record )
    {
      result = record;
      *(unsigned short *)(record + 8) = -126;
    }
  }
  return result;
}
