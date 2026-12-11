/* Inverse of push_scope_same (0047b240), from its code: push_scope_entry of the halfword
   as both halves, the value its (a halfword in the low 16 bits).  So the entry now has
   both halves the argument (push_scope_entry's inverse, the top before 4 more):
   inv_push_scope_same, 1 with *top_before, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_push_scope_same(short half, unsigned int value, unsigned int *top_before)
{
  return inv_push_scope_entry(half, half, (short)value, top_before);
}
