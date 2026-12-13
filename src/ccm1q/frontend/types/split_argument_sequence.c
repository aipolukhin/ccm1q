#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsAction *__cdecl add_svstk_push(int, int);
extern void __cdecl reset_expression_rewrite_state(int);
extern int __cdecl bbl_split(int, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_logical_not(SdsExpression *);
extern int __cdecl bbl_ebcc(int, ccm1q_expression_view *, unsigned int *);
extern int __cdecl bbl_beg(int);
extern SdsExpression *__cdecl make_unary_node(unsigned char, unsigned int, unsigned int *);
extern int __cdecl bbl_aexp(int, SdsExpression *);
extern int __cdecl ccm1q_record_existing(int);
extern void __cdecl set_jump_target(int, int);
extern int __cdecl split_calls_in_tree(int *, int, int);
extern SdsAction *__cdecl bb_iexp_an(int, int, int);
extern SdsAction *__cdecl add_svstk_pop(int, int);
extern int __cdecl header_is_void(unsigned char *);
extern int __cdecl has_side_effects(int);
int __cdecl split_argument_sequence(int block, int split_item, int argument, int in_sequence);

int __cdecl split_argument_sequence(int block, int split_item, int argument, int in_sequence)
{
  SdsExpression *negated_test;
  unsigned int comma_type[2];
  unsigned int *comma_tail;
  int pushed_comma;
  int test_jump;
  int conditional;
  int then_block;
  int push_type[2];
  int else_block;
  int false_block;
  SdsExpression *pushed_value;
  int continuation_block;
  int after_block;
  int then_end_jump;
  int pushed_opcode;
  int argument_opcode;

  argument_opcode = (char)((const SdsExpression *)argument)->opcode;
  switch ( argument_opcode )
  {
    case EXPR_COMMA_KEEP_OPERANDS:
      block = split_argument_sequence(block, split_item, *(unsigned int *)(argument + 28), in_sequence);
      return split_argument_sequence(block, split_item, *(unsigned int *)(argument + 32), in_sequence);
    case EXPR_PUSH_ARGUMENT:
      if ( !in_sequence )
        add_svstk_push(block, split_item);
      reset_expression_rewrite_state(argument);
      pushed_opcode = *(char *)(*(unsigned int *)(argument + 28) + 10);
      if ( pushed_opcode == EXPR_CONDITIONAL || pushed_opcode == EXPR_CONDITIONAL_EFFECTS )
      {
        conditional = *(unsigned int *)(argument + 28);
        continuation_block = bbl_split(block, split_item);
        copy_words8(push_type, (unsigned int *)argument);
        negated_test = make_logical_not(*(SdsExpression **)(conditional + 28));
        test_jump = bbl_ebcc(block, (ccm1q_expression_view *)negated_test, &false_block);
        then_block = bbl_beg(false_block);
        pushed_value = make_unary_node(EXPR_PUSH_ARGUMENT, *(unsigned int *)(conditional + 32), push_type);
        then_block = bbl_aexp(then_block, pushed_value);
        then_end_jump = ccm1q_record_existing(then_block);
        else_block = bbl_beg(then_end_jump);
        set_jump_target(test_jump, else_block);
        pushed_value = make_unary_node(EXPR_PUSH_ARGUMENT, *(unsigned int *)(conditional + 36), push_type);
        else_block = bbl_aexp(else_block, pushed_value);
        after_block = bbl_beg(else_block);
        set_jump_target(then_end_jump, after_block);
        block = continuation_block;
      }
      else if ( pushed_opcode == EXPR_COMMA )
      {
        pushed_comma = *(unsigned int *)(argument + 28);
        block = split_argument_sequence(block, split_item, *(unsigned int *)(pushed_comma + 28), 1);
        *(unsigned int *)(argument + 28) = *(unsigned int *)(pushed_comma + 32);
        block = split_argument_sequence(block, split_item, argument, 1);
      }
      else
      {
        split_calls_in_tree(&block, split_item, *(unsigned int *)(argument + 28));
        bb_iexp_an(block, split_item, argument);
      }
      if ( !in_sequence )
        add_svstk_pop(block, split_item);
      break;
    case EXPR_COMMA:
      block = split_argument_sequence(block, split_item, *(unsigned int *)(argument + 28), in_sequence);
      copy_words8(comma_type, (unsigned int *)argument);
      comma_tail = *(unsigned int **)(argument + 32);
      if ( !header_is_void(comma_type) )
        copy_words8(comma_tail, comma_type);
      return split_argument_sequence(block, split_item, (int)comma_tail, in_sequence);
    default:
      if ( has_side_effects(argument) )
      {
        if ( !in_sequence )
          add_svstk_push(block, split_item);
        split_calls_in_tree(&block, split_item, argument);
        reset_expression_rewrite_state(argument);
        bb_iexp_an(block, split_item, argument);
        if ( !in_sequence )
          add_svstk_pop(block, split_item);
      }
      break;
  }
  return block;
}
