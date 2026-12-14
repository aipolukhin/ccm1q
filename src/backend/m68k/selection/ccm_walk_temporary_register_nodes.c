#include "m68k_selection.h"
#include "compiler_operators.h"

extern unsigned int register_masks[24];
extern int registers_taken;

void ccm_walk_temporary_register_nodes(SdsExpression *node, SdsTemporaryRegisterVisitor visit_register,
                                       int assignment_destination)
{
  int opcode;
  int register_id;

  if (!node)
    return;

  opcode = (signed char)node->opcode;
  if (opcode == EXPR_REGISTER)
  {
    register_id = node->register_id;
    if (register_id != -1 && !(register_masks[register_id] & registers_taken))
      visit_register(node, assignment_destination);
  }
  if (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF)
    return;

  ccm_walk_temporary_register_nodes(node->left_operand, visit_register, opcode == EXPR_ASSIGN);
  if (!(backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY))
    ccm_walk_temporary_register_nodes(node->right_operand, visit_register, 0);
  if (opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS)
    ccm_walk_temporary_register_nodes(node->third_operand, visit_register, 0);
}
