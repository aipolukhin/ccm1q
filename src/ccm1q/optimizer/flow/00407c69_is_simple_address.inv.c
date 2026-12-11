/* Inverse of is_simple_address (00407c69), from its code: a leaf; or an indirection (19)
   of a non-volatile pointer (ispvol) whose operand is a leaf or an ADD (72) of a CONST and a
   VARIABLE either way.  So the value is read by the same rule
   (inv_is_simple_address_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_simple[98] __asm__("DAT_004bd5a0");
extern int __cdecl ispvol_simple(const void *header) __asm__("FUN_00485f64");

int inv_is_simple_address_holds(const InvNode *node, int value)
{
  const InvNode *operand;
  int op = (signed char)node->opcode_0a, in = 0;
  if ( backend_opcode_class_flags_simple[op] & 0x10 )
    in = 1;
  else if ( op == 19 && !ispvol_simple((const void *)node->left_1c) )
  {
    operand = (const InvNode *)node->left_1c, op = (signed char)operand->opcode_0a;
    if ( backend_opcode_class_flags_simple[op] & 0x10 )
      in = 1;
    else if ( op == 72 )
    {
      int left = (signed char)((const InvNode *)operand->left_1c)->opcode_0a, right = (signed char)((const InvNode *)operand->right_20)->opcode_0a;
      in = (right == 8 && left == 9) || (left == 8 && right == 9);
    }
  }
  return in == (value != 0);
}
