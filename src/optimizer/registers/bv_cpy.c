#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char str_bv_cpy_svect[];
extern char str_bv_cpy_count[];
extern char str_bv_cpy_dvect[];
void bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source)
{
  unsigned int i;

  while ( destination )
  {
    if ( !source )
      report_internal_error(str_bv_cpy_svect);
    if ( source->word_count != destination->word_count )
      report_internal_error(str_bv_cpy_count);
    for ( i = 0; destination->word_count > i; ++i )
      destination->words[i] = source->words[i];
    destination = destination->next;
    source = source->next;
  }
  if ( source )
    report_internal_error(str_bv_cpy_dvect);
}
