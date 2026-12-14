#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char str_bv_or_svect[];
extern char str_bv_or_count[];
extern char str_bv_or_dvect[];
void bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source)
{
  unsigned int i;
  unsigned int word_count;

  while ( destination )
  {
    if ( !source )
      report_internal_error(str_bv_or_svect);
    word_count = destination->word_count;
    if ( source->word_count != word_count )
      report_internal_error(str_bv_or_count);
    for ( i = 0; word_count > i; ++i )
      destination->words[i] |= source->words[i];
    destination = destination->next;
    source = source->next;
  }
  if ( source )
    report_internal_error(str_bv_or_dvect);
}
