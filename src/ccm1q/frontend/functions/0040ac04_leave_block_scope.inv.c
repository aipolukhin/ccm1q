/* Inverse of leave_block_scope (0040ac04), from its code: current_block_scope (DAT_004be878)
   moved to its +0 word when that is set; with the flag advance_counter (scope_stack_top
   4 more).  So the scope before is one whose +0 word is the scope now, or the scope now
   itself when its +0 word is 0 (the family; inv_leave_block_scope_holds: 1 when the scope
   given is of it, 0 not); the counter before is advance_counter's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_scope_leave __asm__("DAT_004be878");
int inv_leave_block_scope_holds(const unsigned int *scope_before)
{
  return scope_before[0] ? (const unsigned int *)scope_before[0] == current_block_scope_leave : scope_before == current_block_scope_leave;
}
