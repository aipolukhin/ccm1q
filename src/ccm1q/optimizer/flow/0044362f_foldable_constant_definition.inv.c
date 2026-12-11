/* Inverse of foldable_constant_definition (0044362f), from its code: a use without +0x0c
   whose owner's variable (+0x10, its +0x24) passes ccm_source_lookup (0, forced) and an
   item tree that is a 51 whose right is a foldable leaf (is_foldable_leaf) not a pointer
   CONST... (header_is_pointer, the opcode not 8).  So the value is read by the same tests
   (inv_foldable_constant_definition_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl header_is_pointer_definition(const void *header) __asm__("FUN_00485bb3");

int inv_foldable_constant_definition_holds(const unsigned int *item, const unsigned int *use, int value)
{
  unsigned int tree = 0;
  const unsigned char *action = (const unsigned char *)item[4], *item_block = (const unsigned char *)item[3];
  if ( action[21] && action[21] <= 3 )
    tree = *(const unsigned int *)(action + 24);
  else if ( action[21] == 23 && item_block[36] >= 3 && (item_block[36] <= 5 || item_block[36] == 7) )
    tree = *(const unsigned int *)(item_block + 48);
  if ( use[3] || inv_ccm_source_lookup_holds(*(unsigned char **)((const unsigned char *)use[4] + 36), 0, 1, 1) != 1 )
    return value == 0;
  if ( tree && ((const unsigned char *)tree)[10] == 51 )
  {
    const InvNode *right = *(const InvNode *const *)((const unsigned char *)tree + 32);
    if ( inv_is_foldable_leaf_holds(right, 1) == 1 && (!header_is_pointer_definition(right) || right->opcode_0a != 8) )
      return value == 1;
  }
  return value == 0;
}
