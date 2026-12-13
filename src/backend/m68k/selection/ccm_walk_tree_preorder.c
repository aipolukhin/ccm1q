#include "compiler_abi.h"
#include "compiler_operators.h"
void __cdecl ccm_walk_tree_preorder(SdsExpression *node, void (__cdecl *callback)(SdsExpression *));

void __cdecl ccm_walk_tree_preorder(SdsExpression *node, void (__cdecl *callback)(SdsExpression *))
{
  int opcode;

  if ( node )
  {
    callback(node);
    opcode = (char)node->opcode;
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
    {
      ccm_walk_tree_preorder((SdsExpression *)node->value_or_left, callback);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
        ccm_walk_tree_preorder((SdsExpression *)node->high_word_or_right, callback);
      if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
        ccm_walk_tree_preorder((SdsExpression *)node->flags_or_third, callback);
    }
  }
}
