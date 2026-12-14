#include "compiler_abi.h"
#include "record_copy.h"
#include "instruction_rules.h"

int crunch(ccm1q_expression_view *node, SdsInstructionRule *rule, int, int *, int, int *);
void crunch_node_operands(SdsExpression *node)
{
  unsigned int negate_type[2];
  ccm1q_expression_view *negated_operand;
  ccm1q_expression_view *right_operand;
  ccm1q_expression_view snapshot;

  copy_expression_record(&snapshot, (const ccm1q_expression_view *)node);
  if ( snapshot.opcode == EXPR_ADD )
  {
    if ( backend_parent_rules_by_opcode[EXPR_SUBTRACT] )
    {
      right_operand = (ccm1q_expression_view *)snapshot.high_word_or_right;
      if ( right_operand->opcode == EXPR_NEGATE )
      {
        snapshot.opcode = EXPR_SUBTRACT;
        node->opcode = EXPR_SUBTRACT;
        negated_operand = right_operand;
        copy_type_header(negate_type, right_operand);
        copy_expression_record(negated_operand, (const ccm1q_expression_view *)negated_operand->value_or_left);
        copy_type_header(negated_operand, negate_type);
      }
    }
  }
  if ( (backend_opcode_class_flags[(char)snapshot.opcode] & EXPR_CLASS_BINARY) != 0 )
    crunch(
      (ccm1q_expression_view *)snapshot.high_word_or_right,
      0,
      0,
      0,
      (char)snapshot.opcode,
      (int *)&snapshot.value_or_left);
  if ( (backend_opcode_class_flags[(char)snapshot.opcode] & EXPR_CLASS_UNARY) == 0 || (backend_opcode_class_flags[(char)snapshot.opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
    crunch(
      (ccm1q_expression_view *)snapshot.value_or_left,
      0,
      16,
      0,
      (char)snapshot.opcode,
      0);
  else
    crunch(
      (ccm1q_expression_view *)snapshot.value_or_left,
      0,
      0,
      0,
      (char)snapshot.opcode,
      0);
}
