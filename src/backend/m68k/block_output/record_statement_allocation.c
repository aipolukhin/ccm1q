#include "compiler_abi.h"
#include "statement_allocation.h"

extern int allocation_size;
extern int registers_taken;
extern unsigned int scratch_registers_used;
long long record_statement_allocation(long long context_pair, void *source_context, unsigned int previous_committed_mask)
{
  int frame_offset = (int)context_pair;
  if (allocation_size < frame_offset)
    frame_offset = allocation_size;
  unsigned int used_registers = statement_allocation_registers(context_pair) | registers_taken;
  update_statement_allocation(
    source_context,
    allocation_size,
    scratch_registers_used & ~previous_committed_mask | registers_taken);
  return pack_statement_allocation(frame_offset, used_registers);
}
