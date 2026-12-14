#include "bitmap.h"

char ccm_template_error(char *message);
extern char str_bv_test[];
extern int bitmap_bit_masks[32];

int bv_test_with_word_index(const SdsBitmapChunk *chunk, unsigned int bit, int *chunk_word_index)
{
  unsigned int word_index = bit >> 5;
  while ( chunk && word_index >= chunk->word_count )
  {
    word_index -= chunk->word_count;
    chunk = chunk->next;
  }
  if ( !chunk )
  {
    ccm_template_error(str_bv_test);
    return 0;
  }
  if ( chunk_word_index )
    *chunk_word_index = (int)word_index;
  return (chunk->words[word_index] & bitmap_bit_masks[bit & 31u]) != 0;
}

int bv_test(const SdsBitmapChunk *chunk, unsigned int bit)
{
  return bv_test_with_word_index(chunk, bit, 0);
}
