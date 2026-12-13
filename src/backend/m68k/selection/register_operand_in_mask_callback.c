#include "compiler_abi.h"
#include "compiler_operators.h"
extern int register_mask_used;
extern unsigned int register_masks[24];
extern int wanted_register_mask;
void __cdecl register_operand_in_mask_callback(SdsExpression *node);

void __cdecl register_operand_in_mask_callback(SdsExpression *node)
{
  unsigned int operand;

  if ( (backend_opcode_class_flags[(char)node->opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
  {
    operand = node->value_or_left;
    if ( *(unsigned char *)(operand + 10) == 10
      && *(unsigned int *)(operand + 28) != -1
      && (register_masks[*(unsigned int *)(operand + 28)] & wanted_register_mask) != 0 )
    {
      register_mask_used = 1;
    }
  }
}
