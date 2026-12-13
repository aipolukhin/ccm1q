#include "compiler_abi.h"
#include "statement_allocation.h"

int init_index_chunks(unsigned int entry_count, int flags_word, int minimum_word)
{
  allocate_statement_allocation_chunk(&statement_allocation_chunks);
  SdsStatementAllocationChunk *chunk = statement_allocation_chunks;
  while (entry_count) {
    chunk->count = entry_count > STATEMENT_ALLOCATIONS_PER_CHUNK
        ? STATEMENT_ALLOCATIONS_PER_CHUNK : entry_count;
    for (unsigned int entry = 0; entry < chunk->count; ++entry) {
      chunk->entries[entry].frame_offset = minimum_word;
      chunk->entries[entry].registers = flags_word;
      chunk->lifetime_marks[entry] = 0;
    }
    entry_count -= chunk->count;
    if (entry_count) {
      allocate_statement_allocation_chunk(&chunk->next);
      chunk = chunk->next;
    } else {
      chunk->next = NULL;
    }
  }
  return (int)chunk;
}
