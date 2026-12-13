#include "compiler_abi.h"
#include "register_reuse.h"
#include "compiler_operators.h"

void claim_reused_registers_in_tree(unsigned int subtree, int skip_search, int parent_opcode, int operand_in_place)
{
  int subtree_opcode;

  if ( subtree )
  {
    find_reused_register((SdsExpression *)subtree, skip_search, SDS_REUSE_USE_REGISTER, parent_opcode, operand_in_place);
    subtree_opcode = *(char *)(subtree + 10);
    if ( (backend_opcode_class_flags[subtree_opcode] & EXPR_CLASS_LEAF) == 0 )
    {
      claim_reused_registers_in_tree(*(unsigned int *)(subtree + 28), backend_opcode_class_flags[subtree_opcode] & EXPR_CLASS_CHANGES_OPERAND, subtree_opcode, 1);
      if ( (backend_opcode_class_flags[subtree_opcode] & EXPR_CLASS_UNARY) == 0 )
      {
        claim_reused_registers_in_tree(*(unsigned int *)(subtree + 32), 0, subtree_opcode, 0);
        if ( (backend_opcode_class_flags[subtree_opcode] & EXPR_CLASS_BINARY) == 0 )
          claim_reused_registers_in_tree(*(unsigned int *)(subtree + 36), 0, subtree_opcode, 0);
      }
    }
  }
}
