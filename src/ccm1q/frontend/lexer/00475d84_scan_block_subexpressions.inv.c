/* Inverse of scan_block_subexpressions (00475d84), from its code: along the block's items
   (+0x18, by +4) each one made the current occurrence item (DAT_004b9900), its tree
   (item_tree) scanned for local subexpressions (scan_exp) when the item is a single use
   reference (single_use_reference) and the tree has no conditional (contains_conditional),
   then its objects marked (mark_objects_of_item); the value 0.  So the trace of those calls
   is a member when it is that walk's, the current item the last (inv_scan_block_subexpressions_member:
   1, or 0); each call's effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_item_scan __asm__("DAT_004b9900");
int inv_scan_block_subexpressions_member(const unsigned int *block, int value, const InvDriverCall *calls, int count)
{
  const unsigned int *item, *last = 0;
  int at = 0;
  for ( item = (const unsigned int *)block[6]; item; item = (const unsigned int *)item[1] )
  {
    unsigned int tree;
    if ( at + 2 > count || calls[at].kind != INV_DRIVER_ITEM_TREE || calls[at].a != (unsigned int)item || calls[at + 1].kind != INV_DRIVER_SINGLE_USE
         || calls[at + 1].a != (unsigned int)item )
      return 0;
    tree = calls[at].value;
    if ( calls[at + 1].value )
    {
      at += 2;
      if ( at >= count || calls[at].kind != INV_DRIVER_CONTAINS_CONDITIONAL || calls[at].a != tree )
        return 0;
      if ( !calls[at++].value && (at >= count || calls[at].kind != INV_DRIVER_SCAN_EXP || calls[at++].a != tree) )
        return 0;
    }
    else
      at += 2;
    if ( at >= count || calls[at].kind != INV_DRIVER_MARK_ITEM || calls[at++].a != (unsigned int)item )
      return 0;
    last = item;
  }
  return at == count && value == 0 && (!last || current_item_scan == last);
}
