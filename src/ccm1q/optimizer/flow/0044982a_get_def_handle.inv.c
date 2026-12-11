/* Inverse of get_def_handle (0044982a), from its code: the event below the definition
   count (DAT_004bd644; else the template error) looked up in the definition handles
   (DAT_004b85e8, get_handle); a handle flagged at +0x14 (its low byte) gives 0.  So a
   handle gives get_handle's events below the count (it unflagged); 0 the events whose
   handle is none or flagged (inv_get_def_handle_holds reads one). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *definition_handles_def __asm__("DAT_004b85e8");
extern unsigned int definition_count_def __asm__("DAT_004bd644");

int inv_get_def_handle(const void *handle, unsigned int *indices, int max)
{
  int n, k, kept = 0;
  if ( !handle || ((const unsigned char *)handle)[20] )
    return 0;
  for ( n = inv_get_handle((const unsigned char *const *)&definition_handles_def, handle, indices, max), k = 0; k < n && k < max; ++k )
    if ( indices[k] < definition_count_def )
      indices[kept++] = indices[k];
  return kept;
}

int inv_get_def_handle_holds(unsigned int event_index, const void *value)
{
  const unsigned char *chunk = definition_handles_def;
  const unsigned char *handle;
  unsigned int index = event_index;
  if ( event_index >= definition_count_def )
    return 0;
  while ( chunk && *(const unsigned short *)(chunk + 4) <= index )
    index -= *(const unsigned short *)(chunk + 4), chunk = *(const unsigned char *const *)chunk;
  if ( !chunk )
    return 0;
  handle = ((const unsigned char *const *)(chunk + 8))[index];
  return value == (handle && handle[20] ? 0 : handle);
}
