#include "compiler_abi.h"
#include "flow_blocks.h"
#include "compiler_operators.h"
#include "fold_analysis.h"
#include "ir_action_codes.h"


int block_tests_symbol(const SdsSourceFlowBlock *block,
                       const SdsSourceScopeOwner *tested_owner,
                       const SdsSourceStatement *definition,
                       unsigned int caller_comparison_word)
{
  const SdsSourceScopeOwner *condition_owner = (const SdsSourceScopeOwner *)caller_comparison_word;

  if (block->branch_kind == SDS_BRANCH_CONDITIONAL) {
    const SdsExpression *condition = block->branch_expression;
    if (condition->opcode == EXPR_LOGICAL_NOT) {
      const SdsExpression *operand = condition->left_operand;
      condition_owner = operand->source_owner;
      if (condition_owner == tested_owner)
        return 1;
    }
  } else {
    if (block->branch_kind != SDS_BRANCH_RETURN_VALUE)
      return 0;
    condition_owner = block->branch_expression->source_owner;
    if (condition_owner == tested_owner)
      return 1;
  }

  const SdsExpression *assignment = item_tree(definition);
  if (assignment->opcode == EXPR_ASSIGN) {
    const SdsExpression *source = assignment->right_operand;
    if (source->source_owner && condition_owner == source->source_owner)
      return 2;
  }
  return 0;
}
