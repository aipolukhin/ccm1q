#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char str_bv_and_svect_3[];
extern char str_bv_and_count_3[];
extern char str_bv_and_dvect_3[];
int bv_and_any(SdsBitmapChunk *destination, const SdsBitmapChunk *source)
{
  unsigned int word_index;
  int has_nonzero_word;

  has_nonzero_word = 0;
  while ( destination )
  {
    if ( !source )
      report_internal_error(str_bv_and_svect_3);
    if ( destination->word_count != source->word_count )
      report_internal_error(str_bv_and_count_3);
    for ( word_index = 0; destination->word_count > word_index; ++word_index )
    {
      destination->words[word_index] &= source->words[word_index];
      if ( destination->words[word_index] )
        has_nonzero_word |= 1u;
    }
    destination = destination->next;
    source = source->next;
  }
  if ( source )
    report_internal_error(str_bv_and_dvect_3);
  return has_nonzero_word;
}
