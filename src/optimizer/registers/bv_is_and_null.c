#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char str_bv_is_and_null_svect[];
extern char str_bv_is_and_null_count[];
extern char str_bv_is_and_null_dvect[];
int bv_is_and_null(const SdsBitmapChunk *first, const SdsBitmapChunk *second)
{
  unsigned int i;
  unsigned int word_count;

  while ( first )
  {
    if ( !second )
      report_internal_error(str_bv_is_and_null_svect);
    word_count = first->word_count;
    if ( second->word_count != word_count )
      report_internal_error(str_bv_is_and_null_count);
    for ( i = 0; word_count > i; ++i )
    {
      if ( (second->words[i] & first->words[i]) != 0 )
        return 0;
    }
    first = first->next;
    second = second->next;
  }
  if ( second )
    report_internal_error(str_bv_is_and_null_dvect);
  return 1;
}
