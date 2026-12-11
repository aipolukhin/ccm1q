/* Inverse of fold_complex (00444c43), from its code: an assignment (51) of a plain constant
   (opcode 8 without flag 8): the constant copied (backend_copy_expression_node), converted to
   the destination's type (on the stack), 0 when it is the destination already
   (ccm_same_expression); else copied over the destination and, under the block's item's
   (+0x14 then +0x0c) diagnostic position, that item's tree evaluated (item_tree, eval_en), the
   changed word or'ed with it.  Any other expression copied over the destination, the item's
   action made 29, the label's flag 2 marked (mark_label_flag2).  The value 1 then.  So the
   arguments, the expression's state and the trace give the value and the changed word before
   ((word & care) == bits) (inv_fold_complex_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

int inv_fold_complex_member(const void *block, const void *item, const void *expression, const void *destination, const unsigned int *changed, int value,
                            const InvDriverCall *calls, int count, unsigned int *care, unsigned int *bits)
{
  const InvNode *e = expression;
  unsigned int source_item = *(const unsigned int *)(*(const unsigned int *)((const unsigned char *)block + 20) + 12), right;
  int k = 0;
  *care = 0xffffffffu, *bits = *changed;
  if ( e->opcode_0a == 51 && (right = e->right_20, ((const InvNode *)right)->opcode_0a == 8 && !(((const InvNode *)right)->flags_08 & 8)) )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_COPY_NODE, right) || !record_is(calls, count, k + 1, INV_DRIVER_CONVERT, calls[k].value)
         || !record_is(calls, count, k + 2, INV_DRIVER_SAME_EXPRESSION, (unsigned int)destination) || calls[k + 2].b != calls[k + 1].value )
      return 0;
    if ( calls[k + 2].value )
      return k + 3 == count && !value;
    k += 3;
    if ( !record_is(calls, count, k, INV_DRIVER_ITEM_TREE, source_item) || !record_is(calls, count, k + 1, INV_DRIVER_EVAL_EN, calls[k].value) )
      return 0;
    if ( calls[k + 1].value )
    {
      if ( !(*changed & 1) )
        return 0;
      *care = ~1u, *bits = *changed & ~1u;
    }
    return k + 2 == count && value == 1;
  }
  if ( ((const unsigned char *)*(const unsigned int *)((const unsigned char *)item + 16))[21] != 29 )
    return 0;
  return record_is(calls, count, k, INV_DRIVER_MARK_FLAG2, (unsigned int)block) && calls[k].b == (unsigned int)item && k + 1 == count && value == 1;
}
