/* 00410af0 bv_new (READ: new bit vector (Python port _bitmap_new)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl allocate_bitmap(SdsBitmapChunkCandidate **, int) __asm__("FUN_00429e08");
SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");

SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones)
{
  int chunk_words; // [esp+Ch] [ebp-28h]
  SdsBitmapChunkCandidate *chunk; // [esp+10h] [ebp-24h] BYREF
  int word_position; // [esp+14h] [ebp-20h]
  unsigned int low_bits; // [esp+18h] [ebp-1Ch]
  unsigned int words_left; // [esp+1Ch] [ebp-18h]
  int fill; // [esp+20h] [ebp-14h]
  SdsBitmapChunkCandidate *current; // [esp+24h] [ebp-10h]
  SdsBitmapChunkCandidate *first_chunk; // [esp+28h] [ebp-Ch]
  SdsBitmapChunkCandidate *tail; // [esp+2Ch] [ebp-8h]
  int last_word; // [esp+30h] [ebp-4h]

  first_chunk = nullptr;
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
    chunk->next = nullptr;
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
