#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char str_bv_cmp_svect[];
extern char str_bv_cmp_count[];
extern char str_bv_cmp_dvect[];
int bv_cmp(const SdsBitmapChunk *first, const SdsBitmapChunk *second)
{
  unsigned int i;

  while ( first )
  {
    if ( !second )
      report_internal_error(str_bv_cmp_svect);
    if ( first->word_count != second->word_count )
      report_internal_error(str_bv_cmp_count);
    for ( i = 0; first->word_count > i; ++i )
    {
      if ( first->words[i] != second->words[i] )
        return 1;
    }
    first = first->next;
    second = second->next;
  }
  if ( second )
    report_internal_error(str_bv_cmp_dvect);
  return 0;
}
