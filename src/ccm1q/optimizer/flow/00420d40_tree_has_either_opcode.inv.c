/* Inverse of tree_has_either_opcode (00420d40), from its code: the walker
   (ccm_walk_tree_preorder, opcode_present_callback) looks for the first opcode, then, not
   found, for the second; the value (DAT_004b74bc) whether one was; the wanted opcode
   (DAT_004b74c0) the first when found, else the second.  So the value and the globals are
   read by the same walk (inv_tree_has_either_opcode_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_either[98] __asm__("DAT_004bd5a0");
extern char wanted_opcode_either __asm__("DAT_004b74c0");
extern int opcode_present_either __asm__("DAT_004b74bc");

static int has(const InvNode *node, char opcode, int depth)
{
  int op, f;
  if ( !node || depth > 4096 )
    return 0;
  if ( (char)node->opcode_0a == opcode )
    return 1;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_either[op];
  if ( f & 0x10 )
    return 0;
  return has((const InvNode *)node->left_1c, opcode, depth + 1) || (!(f & 0x20) && has((const InvNode *)node->right_20, opcode, depth + 1))
         || ((op == 96 || op == 97) && has((const InvNode *)node->third_24, opcode, depth + 1));
}

int inv_tree_has_either_opcode_holds(const InvNode *node, char first, char second, int value)
{
  int found_first = has(node, first, 0), found = found_first || has(node, second, 0);
  return found == (value != 0) && opcode_present_either == value && wanted_opcode_either == (found_first ? first : second);
}
