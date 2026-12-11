/* Inverse of count_expression_occurrences (00420b3b), from its code: the count and the
   first set 0, the target the given expression, then the preorder walk with
   count_same_expression; the count returned.  So the three globals before any (all set
   by the call); after: the target the expression, the count the nodes of the tree the same
   expression as it (in the walk's order), the first the first of them (0 for none), the
   value the count, and the compare flag DAT_004bb8ac 1 when a comparison set it (before
   any; *flag_any), else as it was.  1 when the state after is the call's, else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int same_expression_count_occurrences __asm__("DAT_004b74ec");
extern const InvNode *same_expression_target_occurrences __asm__("DAT_004b74e8");
extern const InvNode *first_same_expression_occurrences __asm__("DAT_004b74e4");
extern int compare_saw_volatile_occurrences __asm__("DAT_004bb8ac");
extern char backend_opcode_class_flags_occurrences[98] __asm__("DAT_004bd5a0");

static int count, marks;
static const InvNode *first;

static void walk(const InvNode *node, const InvNode *target, int depth)
{
  int op, f;
  if ( !node || depth > 4096 )
    return;
  marks |= inv_ccm_same_expression_marks(node, target);
  if ( inv_ccm_same_expression_holds(node, 1, target) && !count++ )
    first = node;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_occurrences[op];
  if ( f & 0x10 )
    return;
  walk((const InvNode *)node->left_1c, target, depth + 1);
  if ( !(f & 0x20) )
    walk((const InvNode *)node->right_20, target, depth + 1);
  if ( op == 96 || op == 97 )
    walk((const InvNode *)node->third_24, target, depth + 1);
}

int inv_count_expression_occurrences(const InvNode *tree, const InvNode *target, int value, int *flag_any)
{
  count = 0, marks = 0, first = 0;
  walk(tree, target, 0);
  *flag_any = marks;
  return value == count && same_expression_count_occurrences == count && same_expression_target_occurrences == target
         && first_same_expression_occurrences == first && (!marks || compare_saw_volatile_occurrences == 1);
}
