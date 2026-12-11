/* Inverse of simple_address_operand (0043d7f1), from its code: 1 for an integer or pointer
   ADD of an address register (REG of ccm_is_address_register_id) and a CONST or a 25 over
   a 12 node (either order: the register on the left first); else leaf_operand_class(node,
   0) not -2 and not a floating CONST.  The node is not changed but a VARIABLE's symbol
   mark (leaf_operand_class).  So the nodes giving a value are read by those rules
   (inv_simple_address_operand_holds; *mark_any as leaf_operand_class's). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl header_is_integer_simple(const void *header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer_simple(const void *header) __asm__("FUN_00485bb3");
extern int __cdecl header_is_floating_simple(const void *header) __asm__("FUN_00485b0e");
extern int __cdecl is_address_register_simple(int register_id) __asm__("FUN_00471155");

static int offset(const InvNode *node)
{
  return node->opcode_0a == 8 || (node->opcode_0a == 25 && ((const InvNode *)node->left_1c)->opcode_0a == 12);
}

int inv_simple_address_operand_holds(const InvNode *node, int value, int *mark_any)
{
  int got;
  *mark_any = 0;
  if ( (header_is_integer_simple(node) || header_is_pointer_simple(node)) && node->opcode_0a == 72 )
  {
    const InvNode *left = (const InvNode *)node->left_1c, *right = (const InvNode *)node->right_20;
    if ( left->opcode_0a == 10 && is_address_register_simple((int)left->left_1c) )
    {
      if ( offset(right) )
        return value == 1;
    }
    else if ( right->opcode_0a == 10 && is_address_register_simple((int)right->left_1c) && offset(left) )
      return value == 1;
  }
  got = inv_leaf_operand_class_value(node, mark_any) != -2 && (node->opcode_0a != 8 || !header_is_floating_simple(node));
  if ( *mark_any && !(*(const unsigned int *)(node->left_1c + 8) & 0x800000) )
    return 0;
  return got == value;
}
