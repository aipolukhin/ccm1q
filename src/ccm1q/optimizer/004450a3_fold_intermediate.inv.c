/* Inverse of fold_intermediate (004450a3), from its code: the destination a copy of the
   expression's right operand (copy_words48), the item's action made 29 (folded), the label's
   flag 2 marked (mark_label_flag2 of the block and the item); the block's item (+0x1c) under
   its diagnostic position: its tree (item_tree) evaluated (eval_en) unless it has effects
   (has_side_effects), the changed word or'ed with the evaluation.  So the arguments and the
   trace give the changed word before ((word & care) == bits: bit 0 free when the evaluation
   gave 1) (inv_fold_intermediate_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

int inv_fold_intermediate_member(const void *block, const void *item, const void *expression, const void *destination, const unsigned int *changed,
                                 const InvDriverCall *calls, int count, unsigned int *care, unsigned int *bits)
{
  unsigned int source_item = *(const unsigned int *)((const unsigned char *)block + 28), tree;
  int k = 0;
  *care = 0xffffffffu, *bits = *changed;
  if ( ((const unsigned char *)*(const unsigned int *)((const unsigned char *)item + 16))[21] != 29 )
    return 0;
  if ( !record_is(calls, count, k, INV_DRIVER_MARK_FLAG2, (unsigned int)block) || calls[k].b != (unsigned int)item )
    return 0;
  if ( !record_is(calls, count, ++k, INV_DRIVER_ITEM_TREE, source_item) )
    return 0;
  tree = calls[k++].value;
  if ( !record_is(calls, count, k, INV_DRIVER_HAS_SIDE_EFFECTS, tree) )
    return 0;
  if ( calls[k++].value )
    return k == count;
  if ( !record_is(calls, count, k, INV_DRIVER_EVAL_EN, tree) )
    return 0;
  if ( calls[k].value )   /* (or'ed with 1: the bit before free) */
  {
    if ( !(*changed & 1) )
      return 0;
    *care = ~1u, *bits = *changed & ~1u;
  }
  (void)expression, (void)destination;
  return k + 1 == count;
}
