#include "compiler_abi.h"
#include "compiler_operators.h"
#include "fold_analysis.h"
#include "ir_action_codes.h"

int item_tree(int statement_address);

int block_tests_symbol(const SdsSourceFlowBlock *block,
                       const SdsSourceScopeOwner *tested_owner,
                       const SdsSourceStatement *definition,
                       unsigned int caller_comparison_word)
{
  unsigned int condition_owner = caller_comparison_word;

  if (block->branch_kind == SDS_BRANCH_CONDITIONAL) {
    const SdsExpression *condition = block->branch_expression;
    if (condition->opcode == EXPR_LOGICAL_NOT) {
      const SdsExpression *operand = (const SdsExpression *)condition->value_or_left;
      condition_owner = operand->rewrite_owner;
      if (condition_owner == (unsigned int)tested_owner)
        return 1;
    }
  } else {
    if (block->branch_kind != SDS_BRANCH_RETURN_VALUE)
      return 0;
    condition_owner = block->branch_expression->rewrite_owner;
    if (condition_owner == (unsigned int)tested_owner)
      return 1;
  }

  const SdsExpression *assignment = (const SdsExpression *)item_tree((int)definition);
  if (assignment->opcode == EXPR_ASSIGN) {
    const SdsExpression *source = (const SdsExpression *)assignment->high_word_or_right;
    if (source->rewrite_owner && condition_owner == source->rewrite_owner)
      return 2;
  }
  return 0;
}
