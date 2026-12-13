#include "compiler_abi.h"
extern unsigned int __cdecl allocate_bitmap(SdsBitmapChunk **, int);
SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);

SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones)
{
  int chunk_words;
  SdsBitmapChunk *chunk;
  int word_position;
  unsigned int low_bits;
  unsigned int words_left;
  int fill;
  SdsBitmapChunk *current;
  SdsBitmapChunk *first_chunk;
  SdsBitmapChunk *tail;
  int last_word;

  first_chunk = 0;
  words_left = (bit_extent >> 5) + 1;
  if ( fill_ones )
  {
    fill = -1;
    low_bits = bit_extent - 32 * (words_left - 1);
    if ( low_bits == 32 )
      last_word = fill;
    else
      last_word = (1 << low_bits) - 1;
  }
  else
  {
    fill = 0;
    last_word = 0;
  }
  do
  {
    if ( words_left < 0x1FE )
    {
      chunk_words = words_left;
      allocate_bitmap(&chunk, words_left);
    }
    else
    {
      chunk_words = 510;
      allocate_bitmap(&chunk, 510);
    }
    if ( first_chunk )
      tail->next = chunk;
    else
      first_chunk = chunk;
    tail = chunk;
    current = chunk;
    chunk->next = 0;
    current->word_count = chunk_words;
    for ( word_position = 0; chunk_words > word_position; ++word_position )
      *(&current->first_word + word_position) = fill;
    words_left -= chunk_words;
  }
  while ( words_left );
  current = tail;
  *(&tail->word_count + tail->word_count) = last_word;
  return first_chunk;
}
