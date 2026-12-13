#include "compiler_abi.h"
#include "instruction_rules.h"
extern void __cdecl copy_words48(ccm1q_expression_view *destination, const ccm1q_expression_view *source);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl crunch(ccm1q_expression_view *node, SdsInstructionRule *rule, int, int *, int, int *);
void __cdecl crunch_node_operands(SdsExpression *node);

void __cdecl crunch_node_operands(SdsExpression *node)
{
  unsigned int negate_type[2];
  ccm1q_expression_view *negated_operand;
  ccm1q_expression_view *right_operand;
  ccm1q_expression_view snapshot;

  copy_words48(&snapshot, (const ccm1q_expression_view *)node);
  if ( snapshot.opcode == EXPR_ADD )
  {
    if ( backend_parent_rules_by_opcode[EXPR_SUBTRACT] )
    {
      right_operand = (ccm1q_expression_view *)snapshot.high_word_or_right;
      if ( *(unsigned char *)(snapshot.high_word_or_right + 10) == 16 )
      {
        snapshot.opcode = EXPR_SUBTRACT;
        node->opcode = EXPR_SUBTRACT;
        negated_operand = right_operand;
        copy_words8(negate_type, right_operand);
        copy_words48(negated_operand, (const ccm1q_expression_view *)negated_operand->value_or_left);
        copy_words8(negated_operand, negate_type);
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
