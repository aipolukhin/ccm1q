/* Inverse of reuse_register_value (00485255), from its code: a non-leaf node compared with
   each reuse entry's expression in order (ccm_same_expression, compare_saw_volatile cleared
   before each); the first equal one without a volatile read claims the entry's register for
   the node (claim_reused_register, keep 1), and the walk ends.  So the trace (the compares
   with their volatile flag, the claim's pre-order record), the entries and the node's opcode
   before (the claim makes the node a register: opcode 10) give the claim
   (inv_reuse_register_value_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int *reuse_entries_reuse __asm__("DAT_004bb8a8");
extern char backend_opcode_class_flags_reuse[98] __asm__("DAT_004bd5a0");
int inv_reuse_register_value_member(const unsigned char *node, signed char opcode_before, const InvDriverCall *calls, int count)
{
  const unsigned int *entry;
  int k = 0;
  if ( !reuse_entries_reuse || (backend_opcode_class_flags_reuse[opcode_before] & 0x10) )
    return count == 0;
  for ( entry = reuse_entries_reuse; entry; entry = (const unsigned int *)entry[0] )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_SAME_EXPRESSION || calls[k].a != (unsigned int)node || calls[k].b != entry[3] )
      return 0;
    if ( calls[k].value && !calls[k].c )
    {
      ++k;
      return k == count - 1 && calls[k].kind == INV_DRIVER_CLAIM && calls[k].a == (unsigned int)node && (short)calls[k].b == *(const short *)(entry + 2)
             && calls[k].c == 1;
    }
    ++k;
  }
  return k == count;
}
