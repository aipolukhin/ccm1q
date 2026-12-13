#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned int register_masks[24];
extern int registers_taken;
void __cdecl ccm_walk_temporary_register_nodes(int expression, void (__cdecl *visit_register)(int, int), int assignment_destination);

void __cdecl ccm_walk_temporary_register_nodes(int expression, void (__cdecl *visit_register)(int, int), int assignment_destination)
{
  const SdsExpression *node = (const SdsExpression *)expression;
  int opcode;
  int register_index;

  if ( node )
  {
    opcode = (char)node->opcode;
    if ( opcode == EXPR_REGISTER )
    {
      register_index = node->value_or_left;
      if ( register_index != -1 && (register_masks[register_index] & registers_taken) == 0 )
        visit_register(expression, assignment_destination);
    }
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
    {
      ccm_walk_temporary_register_nodes(node->value_or_left, visit_register, opcode == EXPR_ASSIGN);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
        ccm_walk_temporary_register_nodes(node->high_word_or_right, visit_register, 0);
      if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
        ccm_walk_temporary_register_nodes(node->flags_or_third, visit_register, 0);
    }
  }
}
