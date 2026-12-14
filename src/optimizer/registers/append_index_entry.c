#include "compiler_abi.h"

SdsEventHandleChunk *append_index_entry(SdsEventHandleTable *table, void *entry)
{
  if (!table->tail) {
    allocate_index_chunk(&table->head);
    table->tail = table->head;
  }
  if (table->tail->count == SDS_EVENT_HANDLES_PER_CHUNK) {
    allocate_index_chunk(&table->tail->next);
    table->tail = table->tail->next;
  }
  SdsEventHandleChunk *tail = table->tail;
  tail->entries[tail->count++] = entry;
  return tail;
}
