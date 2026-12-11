/* 004115d5 bv_clear (READ: every word of a bit vector 0) */
#include "ccm1q_raw.h"
void __cdecl bv_clear(SdsBitmapChunkCandidate *destination) __asm__("FUN_004115d5");

void __cdecl bv_clear(SdsBitmapChunkCandidate *destination)
{
  unsigned int i; // [esp+Ch] [ebp-8h]

  while ( destination )
  {
    for ( i = 0; destination->word_count > i; ++i )
      *(&destination->first_word + i) = 0;
    destination = destination->next;
  }
}
