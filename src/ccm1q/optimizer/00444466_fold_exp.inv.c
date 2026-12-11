/* Inverse of fold_exp (00444466), from its code: the item's tree (item_tree, the assignment)
   and the use's item (+4) tree (none of either an internal error); the assigned variable's
   single occurrence in the use (find_single_occurrence of the assignment's left side) of the
   same type class (same_type_class), else 0; the assigned value (the assignment's right
   operand) converted to the occurrence's type when the classes differ (convert_for_address)
   and copied over the occurrence; the use's tree evaluated (item_tree again, eval_en); the
   item's action made 29; the value 1.  So the arguments and the trace give the value
   (inv_fold_exp_member: 1, 0, or -1 for the internal error). */
#include "ccm1q_raw.h"
#include "inverse.h"

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

int inv_fold_exp_member(const void *item, const void *use_record, int value, const InvDriverCall *calls, int count)
{
  unsigned int use_item = *(const unsigned int *)((const unsigned char *)use_record + 4), assignment, use_tree, occurrence, assigned;
  int k = 0;
  if ( !record_is(calls, count, k, INV_DRIVER_ITEM_TREE, (unsigned int)item) || !record_is(calls, count, k + 1, INV_DRIVER_ITEM_TREE, use_item) )
    return 0;
  assignment = calls[k].value, use_tree = calls[k + 1].value, k += 2;
  if ( !assignment || !use_tree )
    return -1;   /* (fold_exp: ccm_template_error) */
  if ( !record_is(calls, count, k, INV_DRIVER_FIND_SINGLE, use_tree) || calls[k].b != ((const InvNode *)assignment)->left_1c )
    return 0;
  if ( !(occurrence = calls[k++].value) )
    return k == count && !value;
  if ( !record_is(calls, count, k, INV_DRIVER_SAME_CLASS, occurrence) || calls[k].b != assignment )
    return 0;
  if ( !calls[k++].value )
    return k == count && !value;
  assigned = ((const InvNode *)assignment)->right_20;
  if ( k >= count || calls[k].kind != INV_DRIVER_SAME_CLASS || calls[k].b != assigned )   /* (the occurrence's type copied on the stack) */
    return 0;
  if ( !calls[k++].value )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_CONVERT_FOR_ADDRESS, assigned) || calls[k].b != calls[k - 1].a )
      return 0;
    ++k;
  }
  if ( !record_is(calls, count, k, INV_DRIVER_ITEM_TREE, use_item) || !record_is(calls, count, k + 1, INV_DRIVER_EVAL_EN, calls[k].value) )
    return 0;
  return k + 2 == count && value == 1 && ((const unsigned char *)*(const unsigned int *)((const unsigned char *)item + 16))[21] == 29;
}
