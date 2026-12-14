#include "compiler_abi.h"
#include "m68k_selection.h"
#include "record_copy.h"
#include "instruction_rules.h"

void prepare_expression_operands(SdsExpression *node)
{
  SdsTypeHeader negate_type;
  SdsExpression *negated_operand;
  SdsExpression *right_operand;
  SdsExpression snapshot;

  copy_expression_record(&snapshot, node);
  if ( snapshot.opcode == EXPR_ADD )
  {
    if ( backend_parent_rules_by_opcode[EXPR_SUBTRACT] )
    {
      right_operand = snapshot.right_operand;
      if ( right_operand->opcode == EXPR_NEGATE )
      {
        snapshot.opcode = EXPR_SUBTRACT;
        node->opcode = EXPR_SUBTRACT;
        negated_operand = right_operand;
        copy_type_header(&negate_type, &right_operand->type_header);
        copy_expression_record(negated_operand, negated_operand->left_operand);
        copy_type_header(&negated_operand->type_header, &negate_type);
      }
    }
  }
  if ( (backend_opcode_class_flags[(char)snapshot.opcode] & EXPR_CLASS_BINARY) != 0 )
    select_expression(
      snapshot.right_operand,
      0,
      0,
      0,
      (char)snapshot.opcode,
      &snapshot.left_operand);
  if ( (backend_opcode_class_flags[(char)snapshot.opcode] & EXPR_CLASS_UNARY) == 0 || (backend_opcode_class_flags[(char)snapshot.opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
    select_expression(
      snapshot.left_operand,
      0,
      16,
      0,
      (char)snapshot.opcode,
      0);
  else
    select_expression(
      snapshot.left_operand,
      0,
      0,
      0,
      (char)snapshot.opcode,
      0);
}
