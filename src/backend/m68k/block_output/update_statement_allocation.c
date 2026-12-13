#include "compiler_abi.h"
#include "statement_allocation.h"

int ccm_template_error(char *message);
extern char update_statement_allocation_message[];

unsigned int update_statement_allocation(const SdsSourceStatement *statement,
                                         int frame_offset, unsigned int registers)
{
  unsigned int index = statement->statement_index;
  SdsStatementAllocationChunk *chunk = statement_allocation_chunk_at(&index);

  if (!chunk)
    ccm_template_error(update_statement_allocation_message);
  SdsStatementAllocation *entry = &chunk->entries[index];
  entry->registers |= registers;
  if (entry->frame_offset > frame_offset) {
    entry->frame_offset = frame_offset;
    return (unsigned int)frame_offset;
  }
  return index;
}
