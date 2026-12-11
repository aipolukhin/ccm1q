/* Inverse of strip_operators (00421a29), from its code: in preorder, a node of a class with
   bit 2 reports diagnostic 0x229 (noside) and goes on; while a node is of classes 0x84 or
   opcodes 92/93: 92 becomes 72 with the word at its right operand's +0x1c negated, the
   others take their left operand's 48 bytes but keep their own first 8 (the type); then its
   children (leaf 0x10, unary 0x20, 0x40 no third).  So in the tree after no reached node is
   of those (else no preimage: -1); before, each reached node may have been under any chain
   of the 0x84/93 operators (their other bytes and the inner types lost), and each reached
   ADD (72) may have been a 92 with its right operand's +0x1c word negated (that operand
   then not under a chain: else the 92 negated a pointer the chain was read through).
   Returns the reached ADDs (negated_adds, up to max) and *noside the reached nodes of class
   bit 2 (each one diagnostic). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_strip[98] __asm__("DAT_004bd5a0");

static int adds(const InvNode *node, const InvNode **at, int n, int max, int depth, int *noside)
{
  int op, f;
  if ( !node || n < 0 )
    return n;
  if ( depth > 4096 )
    return -1;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_strip[op];
  if ( (f & 0x84) || op == 92 || op == 93 )
    return -1;
  *noside += (f & 2) != 0;
  if ( op == 72 && node->right_20 )
  {
    if ( n < max )
      at[n] = node;
    ++n;
  }
  if ( f & 0x10 )
    return n;
  n = adds((const InvNode *)node->left_1c, at, n, max, depth + 1, noside);
  if ( f & 0x20 )
    return n;
  n = adds((const InvNode *)node->right_20, at, n, max, depth + 1, noside);
  return f & 0x40 ? n : adds((const InvNode *)node->third_24, at, n, max, depth + 1, noside);
}

int inv_strip_operators(const InvNode *tree, const InvNode **negated_adds, int max, int *noside)
{
  *noside = 0;
  return adds(tree, negated_adds, 0, max, 0, noside);
}
