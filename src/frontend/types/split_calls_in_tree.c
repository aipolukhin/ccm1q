#include "compiler_abi.h"
#include "compiler_operators.h"
#include "expression_splitting.h"
#include "ir_action_codes.h"

int find_argument_sequence(int tree, unsigned char *marked);

int split_calls_in_tree(SdsSourceFlowBlock **block_slot, SdsAction *split_item, SdsExpression *tree)
{
  unsigned char marked;
  SdsExpression *sequence = (SdsExpression *)find_argument_sequence((int)tree, &marked);
  if ( marked )
    split_item->flags |= SDS_ACTION_ARGUMENT_SPLIT_PENDING;

  if ( !sequence )
    return marked != 0;

  *block_slot = split_argument_sequence(*block_slot, split_item, (SdsExpression *)sequence->value_or_left, 0);
  split_calls_in_tree(block_slot, split_item, (SdsExpression *)sequence->high_word_or_right);
  sequence->opcode = EXPR_CALL_NO_ARGUMENTS;
  sequence->value_or_left = sequence->high_word_or_right;
  return 1;
}
