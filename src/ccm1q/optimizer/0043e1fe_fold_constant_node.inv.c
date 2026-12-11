/* Inverse of fold_constant_node (0043e1fe), from its code: a leaf (class 0x10) that is a
   CONST (8) without flag 8, or a VARIABLE (9), 12 or 13.  So the value gives those nodes
   (1) or the rest (0); inv_fold_constant_node_holds reads one. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_fold[98] __asm__("DAT_004bd5a0");

int inv_fold_constant_node_holds(const InvNode *node, int value)
{
  int op = node ? (signed char)node->opcode_0a : 0, in = 0;
  if ( node && (backend_opcode_class_flags_fold[op] & 0x10) )
    in = op == 8 ? !(node->flags_08 & 8) : op == 9 || op == 12 || op == 13;
  return in == (value != 0);
}
