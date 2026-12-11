/* Inverse of add_svstk_push (00407d51), from its code: a new action (alloc_action) of kind
   26 put before the given one of the block (insert_action_before, flags 8), the value it.
   So the value is a fresh action of kind 26 whose next is the given one, linked so in the
   block (inv_add_svstk_push_holds: 1 when it is, 0 not); the place before is
   insert_action_before's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_add_svstk_push_holds(const unsigned char *block, const unsigned int *position, const unsigned int *value)
{
  const unsigned int *previous;
  return inv_alloc_action((const unsigned char *)value) && ((const unsigned char *)value)[21] == 26 && (const unsigned int *)value[0] == position
         && inv_insert_action_before(block, value, 8, &previous);
}
