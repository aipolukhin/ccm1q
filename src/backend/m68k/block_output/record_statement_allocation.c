#include "compiler_abi.h"
extern int allocation_size;
extern int registers_taken;
extern int __cdecl set_ian_asn(int, int, int);
extern unsigned int scratch_registers_used;
long long __cdecl record_statement_allocation(long long context_pair, void *source_context, unsigned int previous_committed_mask);

long long __cdecl record_statement_allocation(long long context_pair, void *source_context, unsigned int previous_committed_mask)
{
  if ( allocation_size < (int)context_pair )
    CCM1Q_LOW_U32(context_pair) = allocation_size;
  CCM1Q_HIGH_U32(context_pair) |= registers_taken;
  set_ian_asn(
    (int)source_context,
    allocation_size,
    scratch_registers_used & ~previous_committed_mask | registers_taken);
  return context_pair;
}
