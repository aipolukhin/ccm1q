#include "compiler_abi.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"
#include "fold_analysis.h"

int has_side_effects(int expression_address);
unsigned int statements_alias(int, unsigned int);
int actions_between_have_kind2(int start_handle_address, int end_handle_address);
int same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
int count_flagged_nodes(SdsExpression *node, short);
int ccm_same_expression(int, int);
int count_expression_occurrences(int, int);
int can_fold_complex(SdsSourceFlowBlock *block, SdsSourceStatement *definition,
                     SdsExpression *assignment, SdsExpression **operand_out)
{
  if ( has_side_effects(assignment->value_or_left) )
    return 0;
  SdsTypeHeader assignment_type = assignment->type_header;
  /* A conditional exit must test the logical negation of the candidate operand. */
  if ( block->branch_kind == SDS_BRANCH_CONDITIONAL )
  {
    *operand_out = block->branch_expression;
    if ( (*operand_out)->opcode == EXPR_LOGICAL_NOT )
    {
      *operand_out = (SdsExpression *)(*operand_out)->value_or_left;
      if ( ccm_same_expression((int)*operand_out, assignment->value_or_left) )
      {
        if ( same_type_class(&(*operand_out)->type_header, &assignment_type) && !count_flagged_nodes(*operand_out, 48) )
          return !statements_alias((int)definition, (int)block->statement_tail) && !actions_between_have_kind2((int)definition, (int)block->statement_tail);
      }
      if ( assignment->opcode == EXPR_ASSIGN
        && ccm_same_expression((int)*operand_out, assignment->high_word_or_right)
        && !count_expression_occurrences(assignment->high_word_or_right, assignment->value_or_left)
        && same_type_class(&(*operand_out)->type_header, &assignment_type) )
      {
        return !statements_alias((int)definition, (int)block->statement_tail) && !actions_between_have_kind2((int)definition, (int)block->statement_tail);
      }
    }
    return 0;
  }
  if ( block->branch_kind != SDS_BRANCH_RETURN_VALUE )
    return 0;
  *operand_out = block->branch_expression;
  if ( (!ccm_same_expression((int)*operand_out, assignment->value_or_left)
     || !same_type_class(&(*operand_out)->type_header, &assignment_type)
     || count_flagged_nodes(*operand_out, 48))
    && (assignment->opcode != EXPR_ASSIGN
     || !ccm_same_expression((int)*operand_out, assignment->high_word_or_right)
     || count_expression_occurrences(assignment->high_word_or_right, assignment->value_or_left)
     || !same_type_class(&(*operand_out)->type_header, &assignment_type)) )
  {
    return 0;
  }
  return !statements_alias((int)definition, (int)block->statement_tail) && !actions_between_have_kind2((int)definition, (int)block->statement_tail);
}
