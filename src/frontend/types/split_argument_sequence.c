#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_actions.h"
#include "expression_operands.h"
#include "type_queries.h"
#include "compiler_operators.h"
#include "expression_splitting.h"

SdsAction *add_svstk_push(int, int);
SdsSourceFlowBlock *bbl_split(SdsSourceFlowBlock *, SdsAction *);
SdsAction *add_svstk_pop(int, int);
SdsSourceFlowBlock *split_argument_sequence(SdsSourceFlowBlock *block, SdsAction *split_item,
                                            SdsExpression *argument, int in_sequence)
{
  SdsExpression *negated_test;
  SdsExpression *comma_tail;
  SdsExpression *pushed;
  SdsSourceFlowBlock *test_jump;
  SdsSourceFlowBlock *then_block;
  SdsTypeHeader push_type;
  SdsSourceFlowBlock *else_block;
  SdsSourceFlowBlock *false_block;
  SdsExpression *pushed_value;
  SdsSourceFlowBlock *continuation_block;
  SdsSourceFlowBlock *after_block;
  SdsSourceFlowBlock *then_end_jump;
  int pushed_opcode;
  int argument_opcode;

  argument_opcode = argument->opcode;
  switch ( argument_opcode )
  {
    case EXPR_COMMA_KEEP_OPERANDS:
      block = split_argument_sequence(block, split_item, argument->left_operand, in_sequence);
      return split_argument_sequence(block, split_item, argument->right_operand, in_sequence);
    case EXPR_PUSH_ARGUMENT:
      if ( !in_sequence )
        add_svstk_push((int)block, (int)split_item);
      reset_expression_rewrite_state(argument);
      pushed = argument->left_operand;
      pushed_opcode = pushed->opcode;
      if ( pushed_opcode == EXPR_CONDITIONAL || pushed_opcode == EXPR_CONDITIONAL_EFFECTS )
      {
        continuation_block = bbl_split(block, split_item);
        push_type = argument->type_header;
        negated_test = make_logical_not(pushed->left_operand);
        test_jump = end_branch_at_block(block, negated_test, &false_block);
        then_block = begin_successor_block(false_block);
        pushed_value = make_unary_node(EXPR_PUSH_ARGUMENT, pushed->right_operand, &push_type);
        then_block = append_expression_at_block(then_block, pushed_value);
        then_end_jump = end_block_with_pending_jump(then_block);
        else_block = begin_successor_block(then_end_jump);
        set_jump_target(test_jump, else_block);
        pushed_value = make_unary_node(EXPR_PUSH_ARGUMENT, pushed->third_operand, &push_type);
        else_block = append_expression_at_block(else_block, pushed_value);
        after_block = begin_successor_block(else_block);
        set_jump_target(then_end_jump, after_block);
        block = continuation_block;
      }
      else if ( pushed_opcode == EXPR_COMMA )
      {
        block = split_argument_sequence(block, split_item, pushed->left_operand, 1);
        argument->left_operand = pushed->right_operand;
        block = split_argument_sequence(block, split_item, argument, 1);
      }
      else
      {
        split_calls_in_tree(&block, split_item, argument->left_operand);
        bb_iexp_an(block, split_item, argument);
      }
      if ( !in_sequence )
        add_svstk_pop((int)block, (int)split_item);
      break;
    case EXPR_COMMA:
      block = split_argument_sequence(block, split_item, argument->left_operand, in_sequence);
      comma_tail = argument->right_operand;
      if ( !header_is_void((unsigned char *)&argument->type_header) )
        comma_tail->type_header = argument->type_header;
      return split_argument_sequence(block, split_item, comma_tail, in_sequence);
    default:
      if ( has_side_effects(argument) )
      {
        if ( !in_sequence )
          add_svstk_push((int)block, (int)split_item);
        split_calls_in_tree(&block, split_item, argument);
        reset_expression_rewrite_state(argument);
        bb_iexp_an(block, split_item, argument);
        if ( !in_sequence )
          add_svstk_pop((int)block, (int)split_item);
      }
      break;
  }
  return block;
}
