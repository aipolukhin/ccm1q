/* Inverse of ccm_expression_identity (0043cf60), from its code: a leaf (0x10) opcode << 16
   + 257 plus its words (8, 9, 10: +0x1c; 12, 13: both; another leaf the template error); a
   node opcode << 16 + 256 plus its operands' (the right unless unary, the third for
   96/97).  So the trees giving an identity are read by that (inv_ccm_expression_identity_holds:
   the sum over the tree, -1 for the template error). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_identity[98] __asm__("DAT_004bd5a0");

static int identity(const InvNode *node, int *error, int depth)
{
  int op, sum;
  if ( !node )
    return 0;
  if ( depth > 4096 )
    return *error = 1, 0;
  op = (signed char)node->opcode_0a;
  if ( backend_opcode_class_flags_identity[op] & 0x10 )
  {
    sum = (op << 16) + 257;
    if ( op == 8 || op == 9 || op == 10 )
      sum += (int)node->left_1c;
    else if ( op == 12 || op == 13 )
      sum += (int)node->right_20 + (int)node->left_1c;
    else
      *error = 1;
    return sum;
  }
  sum = identity((const InvNode *)node->left_1c, error, depth + 1) + (op << 16) + 256;
  if ( !(backend_opcode_class_flags_identity[op] & 0x20) )
    sum += identity((const InvNode *)node->right_20, error, depth + 1);
  if ( op == 96 || op == 97 )
    sum += identity((const InvNode *)node->third_24, error, depth + 1);
  return sum;
}

int inv_ccm_expression_identity_holds(const InvNode *tree, int value)
{
  int error = 0, got = identity(tree, &error, 0);
  return error ? -1 : got == value;
}
