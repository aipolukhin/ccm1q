#include "bitmap.h"

extern int bitmap_bit_masks[32];
int bv_next_set(const SdsBitmapChunk *chunk, int start_bit)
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
    if ( words_skipped + chunk->word_count <= start_word )
    {
      word_bit_base += 32 * chunk->word_count;
    }
    else
    {
      for ( word_index = 0; chunk->word_count > word_index; ++word_index )
      {
        if ( words_skipped + word_index >= start_word )
        {
          for ( bit = word_bit_base; word_bit_base + 32 > bit; ++bit )
          {
            if ( start_bit <= bit && (chunk->words[word_index] & bitmap_bit_masks[bit & 0x1F]) != 0 )
              return bit;
          }
        }
        word_bit_base += 32;
      }
    }
    words_skipped += chunk->word_count;
    chunk = chunk->next;
  }
  return -1;
}
