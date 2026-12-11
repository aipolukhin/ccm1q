/* 00411537 bv_count_bits (READ: the number of set bits over the bitmap's chunks) */
#include "ccm1q_raw.h"
int __cdecl bv_count_bits(_DWORD *chunk) __asm__("FUN_00411537");

int __cdecl bv_count_bits(_DWORD *chunk)
{
  int bits_left; // [esp+Ch] [ebp-14h]
  unsigned int word; // [esp+10h] [ebp-10h]
  unsigned int word_index; // [esp+14h] [ebp-Ch]
  int bit_count; // [esp+1Ch] [ebp-4h]

  bit_count = 0;
  while ( chunk )
  {
    for ( word_index = 0; chunk[1] > word_index; ++word_index )
    {
      word = chunk[word_index + 2];
      for ( bits_left = 32; bits_left; --bits_left )
      {
        if ( (word & 1) != 0 )
          ++bit_count;
        word >>= 1;
      }
    }
    chunk = (_DWORD *)*chunk;
  }
  return bit_count;
}
