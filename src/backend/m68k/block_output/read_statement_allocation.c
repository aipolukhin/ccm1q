#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "statement_allocation.h"

extern char read_statement_allocation_message[];
extern unsigned int scratch_registers;

long long read_statement_allocation(const SdsSourceStatement *statement)
{
  unsigned int index = statement->statement_index;
  const SdsStatementAllocationChunk *chunk = statement_allocation_chunk_at(&index);

  if (!chunk)
    report_internal_error(read_statement_allocation_message);
  const SdsStatementAllocation *entry = &chunk->entries[index];
  return pack_statement_allocation(entry->frame_offset, entry->registers & ~scratch_registers);
}
