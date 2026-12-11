/* Inverse of clear_tree_flag_80 (00472b4a), from its code: each node's flag 0x80 (+8
   halfword) cleared, along its pending list (+0x10) and, for no leaf, its left, its right
   (no unary) and its third (96/97).  So the nodes walked so hold the flag clear (before
   any): their number, -1 when one holds it. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_flag80[98] __asm__("DAT_004bd5a0");

int inv_clear_tree_flag_80(const InvNode *node, int depth)
{
  int op, f, n, k;
  const InvNode *children[4];
  if ( !node )
    return 0;
  if ( depth > 4096 || (node->flags_08 & 0x80) )
    return -1;
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_flag80[op];
  children[0] = (const InvNode *)node->unknown_10, children[1] = f & 0x10 ? 0 : (const InvNode *)node->left_1c;
  children[2] = (f & 0x10) || (f & 0x20) ? 0 : (const InvNode *)node->right_20, children[3] = !(f & 0x10) && (op == 96 || op == 97) ? (const InvNode *)node->third_24 : 0;
  for ( n = 1, k = 0; k < 4; ++k )
  {
    int m = inv_clear_tree_flag_80(children[k], depth + 1);
    if ( m < 0 )
      return -1;
    n += m;
  }
  return n;
}
