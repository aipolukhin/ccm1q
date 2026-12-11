/* 0044928c record_statement_allocation (READ: merges allocation_size/registers_taken of a statement and set_ian_asn) */
#include "ccm1q_raw.h"
extern int allocation_size __asm__("DAT_004bdc20");
extern int registers_taken __asm__("DAT_004bdc24");
extern int __cdecl set_ian_asn(int, int, int) __asm__("FUN_00406678");
extern unsigned int scratch_registers_used __asm__("DAT_004bdca4");
__int64 __cdecl record_statement_allocation(__int64 context_pair, void *source_context, unsigned int previous_committed_mask) __asm__("FUN_0044928c");

__int64 __cdecl record_statement_allocation(__int64 context_pair, void *source_context, unsigned int previous_committed_mask)
{
  if ( allocation_size < (int)context_pair )
    LODWORD(context_pair) = allocation_size;
  HIDWORD(context_pair) |= registers_taken;
  set_ian_asn(
    (int)source_context,
    allocation_size,
    scratch_registers_used & ~previous_committed_mask | registers_taken);
  return context_pair;
}
