#include "compiler_abi.h"
int __cdecl bv_count_bits(unsigned int *chunk);

int __cdecl bv_count_bits(unsigned int *chunk)
{
  int bits_left;
  unsigned int word;
  unsigned int word_index;
  int bit_count;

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
    chunk = (unsigned int *)*chunk;
  }
  return bit_count;
}
