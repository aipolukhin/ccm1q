/* Inverse of find_single_occurrence (00420bbd), from its code: count_same_expression over
   the preorder walk; the value the first one when there is exactly one, else 0.  So the
   value and the counters are read by the same walk (inv_find_single_occurrence_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_single[98] __asm__("DAT_004bd5a0");
extern int same_count_single __asm__("DAT_004b74ec");
extern const InvNode *same_target_single __asm__("DAT_004b74e8");
extern const InvNode *same_first_single __asm__("DAT_004b74e4");

static int walk(const InvNode *node, const InvNode **first, int depth)
{
  int op, f, n = 0;
  if ( !node || depth > 4096 )
    return 0;
  if ( inv_ccm_same_expression_holds(node, 1, same_target_single) == 1 && (++n, !*first) )
    *first = node;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_single[op];
  if ( f & 0x10 )
    return n;
  n += walk((const InvNode *)node->left_1c, first, depth + 1);
  if ( !(f & 0x20) )
    n += walk((const InvNode *)node->right_20, first, depth + 1);
  if ( op == 96 || op == 97 )
    n += walk((const InvNode *)node->third_24, first, depth + 1);
  return n;
}

int inv_find_single_occurrence_holds(const InvNode *node, const InvNode *value)
{
  const InvNode *first = 0;
  int n = walk(node, &first, 0);
  return n == same_count_single && first == same_first_single && value == (n == 1 ? first : 0);
}
