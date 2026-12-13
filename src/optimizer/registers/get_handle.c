#include "compiler_abi.h"
extern int ccm_template_error(char *Source);
extern char str_get_handle[];
SdsEventHandleRecord *get_handle(SdsEventHandleChunk **table, unsigned int event_index)
{
  SdsEventHandleChunk *chunk;

  for ( chunk = *table; chunk && chunk->count <= event_index; chunk = chunk->next )
    event_index -= chunk->count;
  if ( !chunk )
    ccm_template_error(str_get_handle);
  return *(&chunk->first_entry + event_index);
}
