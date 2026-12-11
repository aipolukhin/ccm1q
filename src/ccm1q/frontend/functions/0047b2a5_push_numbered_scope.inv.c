/* Inverse of push_numbered_scope (0047b2a5), from its code: the scope number DAT_004b991c
   one more, push_scope_same of it, the value its.  So the number before is the number now
   less one and the entry now both halves the number (push_scope_same's inverse):
   inv_push_numbered_scope, 1 with *top_before and *number_before, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern short scope_number_numbered __asm__("DAT_004b991c");
int inv_push_numbered_scope(unsigned int value, unsigned int *top_before, short *number_before)
{
  if ( !inv_push_scope_same(scope_number_numbered, value, top_before) )
    return 0;
  *number_before = (short)(scope_number_numbered - 1);
  return 1;
}
