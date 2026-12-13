#include "compiler_abi.h"

void bv_clear(SdsBitmapChunk *destination)
{
  unsigned int i;

  while ( destination )
  {
    for ( i = 0; destination->word_count > i; ++i )
      *(&destination->first_word + i) = 0;
    destination = destination->next;
  }
}
