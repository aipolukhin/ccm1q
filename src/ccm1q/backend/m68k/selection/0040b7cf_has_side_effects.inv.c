/* Inverse of has_side_effects (0040b7cf), from its code: 0 for no tree; 1 for a node with
   a pending list (+0x10); 0 for a leaf (0x10); 1 for classes 0x86, an indirection
   through a volatile pointer (ispvol of its left), opcodes 32, 33, 92, 93; then a unary
   node (0x20) its left, a binary (0x40) its left or right, 96/97 their right, third or
   left; another opcode: ccm1q_table_failure("has_effects %d", a trap stub of the build).
   The tree is not changed.  So the trees giving a value are read by those rules
   (inv_has_side_effects_holds: 1 when the tree gives the value, 0 when not, -1 when it
   reaches the table failure). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_effects[98] __asm__("DAT_004bd5a0");
extern int __cdecl ispvol_effects(const void *header) __asm__("FUN_00485f64");

static int effects(const InvNode *node, int depth)
{
  int op, f, value;
  if ( !node )
    return 0;
  if ( depth > 4096 )
    return -1;
  if ( node->unknown_10 )
    return 1;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_effects[op];
  if ( f & 0x10 )
    return 0;
  if ( (f & 0x86) || (op == 19 && ispvol_effects((const void *)node->left_1c)) || op == 32 || op == 92 || op == 93 || op == 33 )
    return 1;
  if ( f & 0x20 )
    return effects((const InvNode *)node->left_1c, depth + 1);
  if ( f & 0x40 )
    return (value = effects((const InvNode *)node->left_1c, depth + 1)) ? value : effects((const InvNode *)node->right_20, depth + 1);
  if ( op == 96 || op == 97 )
  {
    if ( (value = effects((const InvNode *)node->right_20, depth + 1)) )
      return value;
    if ( (value = effects((const InvNode *)node->third_24, depth + 1)) )
      return value;
    return effects((const InvNode *)node->left_1c, depth + 1);
  }
  return -1;
}

int inv_has_side_effects_holds(const InvNode *tree, int value)
{
  int got = effects(tree, 0);
  return got < 0 ? -1 : got == (value != 0);
}
