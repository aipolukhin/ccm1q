#include "compiler_abi.h"
#include "compiler_operators.h"

extern int register_mask_used;
extern unsigned int register_masks[24];
extern int wanted_register_mask;
void register_operand_in_mask_callback(SdsExpression *node)
{
  const SdsExpression *operand;

  if ( (backend_opcode_class_flags[(char)node->opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
  {
    operand = (const SdsExpression *)node->value_or_left;
    if ( operand->opcode == EXPR_REGISTER
      && operand->value_or_left != (unsigned int)-1
      && (register_masks[operand->value_or_left] & wanted_register_mask) != 0 )
    {
      register_mask_used = 1;
    }
  }
}
