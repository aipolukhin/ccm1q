#include "compiler_abi.h"

int ccm_template_error(char *Source);
extern char str_get_handle[];
SdsEventHandleRecord *get_handle(const SdsEventHandleTable *table, unsigned int event_index)
{
  SdsEventHandleChunk *chunk;

  for ( chunk = table->head; chunk && chunk->count <= event_index; chunk = chunk->next )
    event_index -= chunk->count;
  if ( !chunk )
    ccm_template_error(str_get_handle);
  return chunk->entries[event_index];
}
