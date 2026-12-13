#include "compiler_abi.h"
#include "compiler_operators.h"
#include "expression_splitting.h"

SdsAction *add_svstk_push(int, int);
void reset_expression_rewrite_state(int);
SdsSourceFlowBlock *bbl_split(SdsSourceFlowBlock *, SdsAction *);
SdsExpression *make_logical_not(SdsExpression *);
int bbl_ebcc(int, ccm1q_expression_view *, unsigned int *);
int bbl_beg(int);
SdsExpression *make_unary_node(unsigned char, unsigned int, unsigned int *);
int bbl_aexp(int, SdsExpression *);
int ccm1q_record_existing(int);
void set_jump_target(int, int);
SdsAction *bb_iexp_an(int, int, int);
SdsAction *add_svstk_pop(int, int);
int header_is_void(unsigned char *);
int has_side_effects(int);
SdsSourceFlowBlock *split_argument_sequence(SdsSourceFlowBlock *block, SdsAction *split_item,
                                            SdsExpression *argument, int in_sequence)
{
  SdsExpression *negated_test;
  SdsExpression *comma_tail;
  SdsExpression *pushed;
  int test_jump;
  int then_block;
  SdsTypeHeader push_type;
  int else_block;
  unsigned int false_block;
  SdsExpression *pushed_value;
  SdsSourceFlowBlock *continuation_block;
  int after_block;
  int then_end_jump;
  int pushed_opcode;
  int argument_opcode;

  argument_opcode = argument->opcode;
  switch ( argument_opcode )
  {
    case EXPR_COMMA_KEEP_OPERANDS:
      block = split_argument_sequence(block, split_item, (SdsExpression *)argument->value_or_left, in_sequence);
      return split_argument_sequence(block, split_item, (SdsExpression *)argument->high_word_or_right, in_sequence);
    case EXPR_PUSH_ARGUMENT:
      if ( !in_sequence )
        add_svstk_push((int)block, (int)split_item);
      reset_expression_rewrite_state((int)argument);
      pushed = (SdsExpression *)argument->value_or_left;
      pushed_opcode = pushed->opcode;
      if ( pushed_opcode == EXPR_CONDITIONAL || pushed_opcode == EXPR_CONDITIONAL_EFFECTS )
      {
        continuation_block = bbl_split(block, split_item);
        push_type = argument->type_header;
        negated_test = make_logical_not((SdsExpression *)pushed->value_or_left);
        test_jump = bbl_ebcc((int)block, (ccm1q_expression_view *)negated_test, &false_block);
        then_block = bbl_beg(false_block);
        pushed_value = make_unary_node(EXPR_PUSH_ARGUMENT, pushed->high_word_or_right, (unsigned int *)&push_type);
        then_block = bbl_aexp(then_block, pushed_value);
        then_end_jump = ccm1q_record_existing(then_block);
        else_block = bbl_beg(then_end_jump);
        set_jump_target(test_jump, else_block);
        pushed_value = make_unary_node(EXPR_PUSH_ARGUMENT, pushed->flags_or_third, (unsigned int *)&push_type);
        else_block = bbl_aexp(else_block, pushed_value);
        after_block = bbl_beg(else_block);
        set_jump_target(then_end_jump, after_block);
        block = continuation_block;
      }
      else if ( pushed_opcode == EXPR_COMMA )
      {
        block = split_argument_sequence(block, split_item, (SdsExpression *)pushed->value_or_left, 1);
        argument->value_or_left = pushed->high_word_or_right;
        block = split_argument_sequence(block, split_item, argument, 1);
      }
      else
      {
        split_calls_in_tree(&block, split_item, (SdsExpression *)argument->value_or_left);
        bb_iexp_an((int)block, (int)split_item, (int)argument);
      }
      if ( !in_sequence )
        add_svstk_pop((int)block, (int)split_item);
      break;
    case EXPR_COMMA:
      block = split_argument_sequence(block, split_item, (SdsExpression *)argument->value_or_left, in_sequence);
      comma_tail = (SdsExpression *)argument->high_word_or_right;
      if ( !header_is_void((unsigned char *)&argument->type_header) )
        comma_tail->type_header = argument->type_header;
      return split_argument_sequence(block, split_item, comma_tail, in_sequence);
    default:
      if ( has_side_effects((int)argument) )
      {
        if ( !in_sequence )
          add_svstk_push((int)block, (int)split_item);
        split_calls_in_tree(&block, split_item, argument);
        reset_expression_rewrite_state((int)argument);
        bb_iexp_an((int)block, (int)split_item, (int)argument);
        if ( !in_sequence )
          add_svstk_pop((int)block, (int)split_item);
      }
      break;
  }
  return block;
}
