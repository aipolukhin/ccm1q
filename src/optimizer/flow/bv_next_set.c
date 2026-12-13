#include "compiler_abi.h"
extern int ccm1q_ref_bit_masks_storage[32];
int __cdecl bv_next_set(unsigned int *chunk, int start_bit);

int __cdecl bv_next_set(unsigned int *chunk, int start_bit)
{
  int bit;
  unsigned int word_index;
  unsigned int start_word;
  int words_skipped;
  int word_bit_base;

  start_word = start_bit / 32;
  word_bit_base = 0;
  words_skipped = 0;
  while ( chunk )
  {
    if ( words_skipped + chunk[1] <= start_word )
    {
      word_bit_base += 32 * chunk[1];
    }
    else
    {
      for ( word_index = 0; chunk[1] > word_index; ++word_index )
      {
        if ( words_skipped + word_index >= start_word )
        {
          for ( bit = word_bit_base; word_bit_base + 32 > bit; ++bit )
          {
            if ( start_bit <= bit && (chunk[word_index + 2] & ccm1q_ref_bit_masks_storage[bit & 0x1F]) != 0 )
              return bit;
          }
        }
        word_bit_base += 32;
      }
    }
    words_skipped += chunk[1];
    chunk = (unsigned int *)*chunk;
  }
  return -1;
}
