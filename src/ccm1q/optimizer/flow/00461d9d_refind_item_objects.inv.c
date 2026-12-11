/* Inverse of refind_item_objects (00461d9d), from its code: the current handle DAT_004b8790
   the item, its uses cleared (clear_use_list), the tree's objects found anew
   (rfind_objects with the parent opcodes 4, 4, no indirection, access 4, 4; opt_5b a dump,
   004636a7); the value rfind_objects'.  So the state after reads the handle the item, and
   the calls made are those two in order with those arguments and the value rfind_objects'
   (calls[]: kind 1 clear_use_list(item), kind 2 rfind_objects(tree, ...) with its value;
   their effects their own inverses'): 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *current_handle_refind __asm__("DAT_004b8790");

int inv_refind_item_objects(const void *item, const InvNode *tree, int value, const InvRefindCall *calls, int count)
{
  if ( current_handle_refind != item || count != 2 )
    return 0;
  if ( calls[0].kind != 1 || calls[0].item != item )
    return 0;
  return calls[1].kind == 2 && calls[1].tree == tree && calls[1].a2 == 4 && calls[1].a3 == 4 && !calls[1].a4 && calls[1].a5 == 4 && calls[1].a6 == 4 && calls[1].value == value;
}
