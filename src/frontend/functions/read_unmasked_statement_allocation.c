#include "compiler_abi.h"
#include "statement_allocation.h"

int ccm_template_error(char *message);
extern char read_unmasked_statement_allocation_message[];

long long read_unmasked_statement_allocation(const SdsSourceStatement *statement)
{
  unsigned int index = statement->statement_index;
  const SdsStatementAllocationChunk *chunk = statement_allocation_chunk_at(&index);

  if (!chunk)
    ccm_template_error(read_unmasked_statement_allocation_message);
  const SdsStatementAllocation *entry = &chunk->entries[index];
  return pack_statement_allocation(entry->frame_offset, entry->registers);
}
