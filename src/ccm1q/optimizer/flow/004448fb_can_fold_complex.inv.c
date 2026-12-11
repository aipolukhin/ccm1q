/* Inverse of can_fold_complex (004448fb), from its code: a node without side effects
   (has_side_effects of its left) against the block's condition (end kind 3: a node 18's
   left; 4: the payload itself; *out that one): the same expression as the node's left of the
   same type class without flag 48 nodes (count_flagged_nodes), or, an assignment (51), the
   same as its right with the left not in it (count_expression_occurrences 0) of the same
   class; then the statements not aliasing (statements_alias) and no expression action
   between (actions_between_have_kind2).  So the value and *out are read by the same tests
   (inv_can_fold_complex_holds; the occurrences counted by a walk of ccm_same_expression,
   the counter globals left alone). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_complex[98] __asm__("DAT_004bd5a0");
extern int __cdecl has_side_effects_complex(const void *node) __asm__("FUN_0040b7cf");
extern int __cdecl same_type_class_complex(const void *first, const void *second) __asm__("FUN_00484806");
extern int __cdecl count_flagged_nodes_complex(const void *node, short flags) __asm__("FUN_00420c5a");
extern int __cdecl same_expression_complex(const void *first, const void *second) __asm__("FUN_004848f7");

static int occurrences(const InvNode *node, const InvNode *target, int depth)
{
  int op, f, n;
  if ( !node || depth > 4096 )
    return 0;
  n = inv_ccm_same_expression_holds(node, 1, target) == 1;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_complex[op];
  if ( f & 0x10 )
    return n;
  n += occurrences((const InvNode *)node->left_1c, target, depth + 1);
  if ( !(f & 0x20) )
    n += occurrences((const InvNode *)node->right_20, target, depth + 1);
  if ( op == 96 || op == 97 )
    n += occurrences((const InvNode *)node->third_24, target, depth + 1);
  return n;
}

static int alias_free(const unsigned char *statement, const unsigned char *block)
{
  return inv_statements_alias_holds(statement, *(const unsigned char *const *)(block + 28), 0) == 1
         && inv_actions_between_have_kind2_holds(statement, *(const unsigned char *const *)(block + 28), 0) == 1;
}

int inv_can_fold_complex_holds(const unsigned char *block, const unsigned char *statement, const InvNode *node, int value, const void *out)
{
  InvType second;
  const InvNode *condition;
  if ( has_side_effects_complex((const void *)node->left_1c) )
    return value == 0;
  memcpy(&second, node, sizeof(second));
  if ( block[36] == 3 )
  {
    condition = *(const InvNode *const *)(block + 48);
    if ( (signed char)condition->opcode_0a != 18 )
      return value == 0 && out == (const void *)condition;
    condition = (const InvNode *)condition->left_1c;
    if ( out != (const void *)condition )
      return 0;
    if ( same_expression_complex(condition, (const void *)node->left_1c) && same_type_class_complex(condition, &second) && !count_flagged_nodes_complex(condition, 48) )
      return (value != 0) == alias_free(statement, block);
    if ( (signed char)node->opcode_0a == 51 && same_expression_complex(condition, (const void *)node->right_20)
         && !occurrences((const InvNode *)node->right_20, (const InvNode *)node->left_1c, 0) && same_type_class_complex(condition, &second) )
      return (value != 0) == alias_free(statement, block);
    return value == 0;
  }
  if ( block[36] != 4 )
    return value == 0;
  condition = *(const InvNode *const *)(block + 48);
  if ( out != (const void *)condition )
    return 0;
  if ( (!same_expression_complex(condition, (const void *)node->left_1c) || !same_type_class_complex(condition, &second) || count_flagged_nodes_complex(condition, 48))
       && ((signed char)node->opcode_0a != 51 || !same_expression_complex(condition, (const void *)node->right_20)
           || occurrences((const InvNode *)node->right_20, (const InvNode *)node->left_1c, 0) || !same_type_class_complex(condition, &second)) )
    return value == 0;
  return (value != 0) == alias_free(statement, block);
}
