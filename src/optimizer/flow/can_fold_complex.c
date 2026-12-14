#include "compiler_abi.h"
#include "type_queries.h"
#include "expression_operands.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"
#include "fold_analysis.h"

int can_fold_complex(SdsSourceFlowBlock *block, SdsSourceStatement *definition,
                     SdsExpression *assignment, SdsExpression **operand_out)
{
  SdsTypeHeader assignment_type;
  SdsExpression *operand;
  SdsSourceStatement *exit;

  if (has_side_effects(assignment->left_operand))
    return 0;

  assignment_type = assignment->type_header;
  switch (block->branch_kind) {
    case SDS_BRANCH_CONDITIONAL:
      /* For a conditional exit the fold is into the negated operand. */
      *operand_out = block->branch_expression;
      if ((*operand_out)->opcode != EXPR_LOGICAL_NOT)
        return 0;
      operand = (*operand_out)->left_operand;
      break;
    case SDS_BRANCH_RETURN_VALUE:
      operand = block->branch_expression;
      break;
    default:
      return 0;
  }
  *operand_out = operand;

  /* A fold into the destination must preserve its address updates. */
  if (!(same_expression(operand, assignment->left_operand) &&
        same_type_class(&operand->type_header, &assignment_type) &&
        !count_flagged_nodes(operand, EXPR_ADDRESS_UPDATE))) {
    if (assignment->opcode != EXPR_ASSIGN ||
        !same_expression(operand, assignment->right_operand) ||
        count_expression_occurrences(assignment->right_operand, assignment->left_operand) ||
        !same_type_class(&operand->type_header, &assignment_type))
      return 0;
  }

  exit = block->statement_tail;
  return !statements_alias(definition, exit) && !has_temporary_binding_between(definition, exit);
}
