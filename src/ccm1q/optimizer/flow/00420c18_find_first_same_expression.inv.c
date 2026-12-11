/* Inverse of find_first_same_expression (00420c18), from its code: the counters reset with the
   target, the tree walked in preorder (ccm_walk_tree_preorder) with count_same_expression:
   the count of nodes the same expression as the target and the first one, the value.  So
   the value and the counters (DAT_004b74ec, DAT_004b74e8, DAT_004b74e4) are read by the
   same walk (inv_find_first_same_expression_holds: the target the global's; the counters
   before any). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_first[98] __asm__("DAT_004bd5a0");
extern int same_count_first __asm__("DAT_004b74ec");
extern const InvNode *same_target_first __asm__("DAT_004b74e8");
extern const InvNode *same_first_first __asm__("DAT_004b74e4");

static int walk(const InvNode *node, const InvNode **first, int depth)
{
  int op, f, n = 0;
  if ( !node || depth > 4096 )
    return 0;
  if ( inv_ccm_same_expression_holds(node, 1, same_target_first) == 1 && (++n, !*first) )
    *first = node;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_first[op];
  if ( f & 0x10 )
    return n;
  n += walk((const InvNode *)node->left_1c, first, depth + 1);
  if ( !(f & 0x20) )
    n += walk((const InvNode *)node->right_20, first, depth + 1);
  if ( op == 96 || op == 97 )
    n += walk((const InvNode *)node->third_24, first, depth + 1);
  return n;
}

int inv_find_first_same_expression_holds(const InvNode *node, const InvNode *value)
{
  const InvNode *first = 0;
  int n = walk(node, &first, 0);
  return n == same_count_first && first == same_first_first && value == first;
}
