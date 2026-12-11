/* Inverse of fold_last (00444704), from its code: the item's tree (item_tree; the other
   item's at +4 too; none: the template error); the single occurrence (find_single_occurrence)
   in the other's tree of the item tree's left (+0x1c), of the same type class
   (same_type_class): its 48 bytes overwritten by the item tree's, the label flagged
   (mark_label_flag2), the item's action kind (+0x15) 29, the value 1; else 0, nothing
   changed.  So the value 1 gives the occurrence's bytes before lost (a node the same as the
   left; inv_fold_last_holds checks the after: the action 29, some node of the other tree
   equal to the item tree). */
#include "ccm1q_raw.h"
#include "inverse.h"

static int has_copy(const InvNode *node, const InvNode *tree, int depth)
{
  extern char backend_opcode_class_flags_fold_last[98] __asm__("DAT_004bd5a0");
  int op, f;
  if ( !node || depth > 4096 )
    return 0;
  if ( node != tree && !memcmp(node, tree, 48) )
    return 1;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_fold_last[op];
  if ( f & 0x10 )
    return 0;
  return has_copy((const InvNode *)node->left_1c, tree, depth + 1) || (!(f & 0x20) && has_copy((const InvNode *)node->right_20, tree, depth + 1))
         || ((op == 96 || op == 97) && has_copy((const InvNode *)node->third_24, tree, depth + 1));
}

int inv_fold_last_holds(const unsigned int *item, const unsigned int *other, int value)
{
  const unsigned char *action = (const unsigned char *)item[4];
  unsigned int tree = 0, other_tree = 0;
  const unsigned char *a, *b;
  if ( !value )
    return 1;
  if ( action[21] != 29 )
    return 0;
  /* (the item tree read with the kind as it was: 1..3 or 23 on the block) */
  a = action, b = (const unsigned char *)item[3];
  tree = *(const unsigned int *)(a + 24);
  if ( !tree && b[36] >= 3 && (b[36] <= 5 || b[36] == 7) )
    tree = *(const unsigned int *)(b + 48);
  a = (const unsigned char *)((const unsigned int *)other[1])[4], b = (const unsigned char *)((const unsigned int *)other[1])[3];
  if ( a[21] && a[21] <= 3 )
    other_tree = *(const unsigned int *)(a + 24);
  else if ( a[21] == 23 && b[36] >= 3 && (b[36] <= 5 || b[36] == 7) )
    other_tree = *(const unsigned int *)(b + 48);
  return tree && other_tree && has_copy((const InvNode *)other_tree, (const InvNode *)tree, 0);
}

/* The generating direction (the decompiler, Phase 12 task 12; moved from the core's fold_last_condition): a closing
   branch with no line of its own.  fold_expressions 004431f6 (at 63-81: a block's last definition's sole use in the
   exit, find_fold_use's kind 4) calls fold_last, which copies the definition's tree over the single occurrence of its
   left in the exit condition (same type class) and kills the action (kind 29); condition_code then crunches the
   definition under the request flag and the branch takes its instruction's own flags (inst 0044db64 at 461).  A
   definition is an item of the block's data flow: an assignment or an assignment operator (class flags 0x44) or an
   operation in place (class 0x80: `x = ~x` made COMPL_IN_PLACE by make_assignment 0040f033 at 172-176, switch
   fold_last_in_place).  So the previous statement's definition as it is, and the condition the test of its left: `!v`
   for BEQ (branch_equal), `v` for BNE, into *exit.  1, else 0.  Traced: the original compiler trace
   analysis/phase12/traces/fold-last-v1.txt (`fifo_count--; if ( fifo_count == 0 ) break;`: SUBQ.W #1,(A1) ; BEQ),
   the original compiler trace (`x = ~x; if ( x )`: NOT.B _x ; BEQ).  O(the definition's nodes) */
int inv_fold_last_generate(const InvTree *definition, int branch_equal, InvTree *exit)
{
  extern char backend_opcode_class_flags_fold_gen[98] __asm__("DAT_004bd5a0");
  const InvTreeNode *root;
  int d, f;
  if ( definition->root < 0 )
    return 0;
  root = &definition->node[definition->root];
  if ( root->opcode < 0 || root->opcode >= 98 || root->left < 0 )
    return 0;
  f = backend_opcode_class_flags_fold_gen[root->opcode];
  if ( (f & 0x44) != 0x44 && !((f & 0x80) && !inv_rules_off("fold_last_in_place")) )
    return 0;
  exit->count = 0;
  if ( (d = inv_inst_tree_graft(exit, definition, root->left)) < 0 )
    return 0;
  exit->root = branch_equal ? inv_inst_tree_add(exit, OP_LNOT, 4, 1, d, -1) : d;
  return exit->root >= 0;
}
