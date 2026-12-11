/* Inverse of ccm1q_construct_49_50 (0040d010: 49 the comma operator, 50 the argument
   list's comma), from its code:

     a = decay_operand(first); b = decay_operand(second);
     50: make_node(50, a, b, b's type), +0x10 = 0;
     49: a = only_effects(a) (0040b97b / 0040b9c6: the side effects of a, its pure parts
       dropped; none: b is returned), a's pending list (+0x10) put before it in a comma,
       make_node(49, a, b, b's type) with b's pending list moved to the comma.

   inv_ccm1q_construct_49_50 returns the operand pairs (each through inv_decay_operand): for 50
   the children; for 49 the left child e when only_effects keeps it as it is
   (effects_kept: an operator only_effects returns whole, or a comma of such), with the
   right child.  Lost: the pure parts only_effects drops (any of them gives e), a left
   side without effects. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl ispvol(InvNode *node) __asm__("FUN_00485f64");

/* whether only_effects (0040b9c6) returns the built node e unchanged */
static int effects_kept(InvNode *e)
{
  int op = e->opcode_0a, flags = backend_opcode_class_flags[op];
  if ( flags & 0x10 )
    return 0;              /* pure: dropped */
  if ( (flags & 0x86) || (op == OP_INDIRECT && ispvol((InvNode *)e->left_1c)) || op == 32 || op == 92 || op == 93 || op == 33 )
    return 1;              /* returned whole */
  if ( op == 49 )
    return effects_kept((InvNode *)e->left_1c) && effects_kept((InvNode *)e->right_20);   /* rebuilt as a comma */
  return 0;
}

int inv_ccm1q_construct_49_50(int op, const InvTree *t, InvTree *firsts, InvTree *seconds, int max)
{
  static InvTree as[8], bs[8];
  const InvTreeNode *n = &t->node[t->root];
  int na, nb, i, j, count = 0;
  InvTree a, b;
  if ( (op != 49 && op != 50) || n->opcode != op || n->left < 0 || n->right < 0 || n->kind != t->node[n->right].kind )
    return 0;
  inv_make_binary_folded_subtree(t, n->left, &a);
  inv_make_binary_folded_subtree(t, n->right, &b);
  if ( op == 49 && !effects_kept(inv_inst_tree_build(&a, a.root)) )
    return 0;
  na = inv_decay_operand(&a, as, 8);
  nb = inv_decay_operand(&b, bs, 8);
  for ( i = 0; i < na; ++i )
    for ( j = 0; j < nb && count < max; ++j )
    {
      firsts[count] = as[i];
      seconds[count] = bs[j];
      ++count;
    }
  return count;
}

/* The node inverse of ccm1q_construct_49_50 (the layered inversion), from its code: both
   operands decayed; for 50 make_node(50, left, right, the right's type) with no pending
   list; for 49 the left's effects (effects_of) — none: the decayed right itself — its
   pending list folded on as a 49 comma (recursively), the right's pending list moved onto
   the comma made (make_node 49 with the right's type).  So a result gives the ways: 1 a
   50 comma (the operands among decay_operand's preimages of its sides); 2 a 49 comma: its
   left an effects_of result without a list (or a 49 comma folding one), its right
   without a list, the right's list before the comma's (+0x10); 4 any node: the decayed
   right of a pure left. */
int inv_ccm1q_construct_49_50_node(const InvNode *result)
{
  int ways = 4, opcode;
  unsigned int left, right;
  InvType type;
  InvNode node;
  if ( !result )
    return 0;
  node = *result, node.unknown_10 = 0;   /* (the pending list goes on after make_node) */
  if ( inv_make_node(&node, &opcode, &left, &right, &type) && left && right && !memcmp(&type, (const InvType *)right, sizeof(type)) )
  {
    if ( opcode == 50 && !result->unknown_10 )
      ways |= 1;
    if ( opcode == 49 && !((const InvNode *)right)->unknown_10 && !((const InvNode *)left)->unknown_10 && (inv_effects_of_node((const InvNode *)left, 0) & 1) )
      ways |= 2;
  }
  return ways;
}
