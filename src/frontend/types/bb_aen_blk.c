#include "compiler_abi.h"
#include "flow_blocks.h"
#include "expression_evaluation.h"
#include "expression_splitting.h"
#include "options_file.h"
#include "compiler_operators.h"

int lib_printf(const char *const Format, ...);
extern char str_presented_to_bb_aen_blk[];
int dump_expression_node(int);
int ccm_template_error(char *Source);
extern char str_bb_aen_blk[];
void conditional_statement_value(int);
int remove_sides(SdsTypeHeader *, SdsExpression **, int, int);
SdsExpression *effects_of(int);
int ispvol(SdsTypeHeader *source);
int has_side_effects(int);
int count_expression_occurrences(SdsExpression *node, int);
extern char str_bb_aen_blk2[];
extern char str_bb_aen_blk_bad_side[];
extern char str_bb_aen_blk_2[];
extern char str_bb_aen_blk_2_bad_side[];
SdsExpression *make_logical_not(SdsExpression *);
int bb_ebcc(int);
int bb_beg(void);
SdsExpression *make_unary_node(unsigned char, unsigned int, unsigned int *);
SdsAction *add_statement_expression(int);
int ccm1q_record_existing(int);
void set_jump_target(int, int);
SdsAction *bb_iexp(unsigned int *, int);
SdsAction *bb_aen_blk(SdsSourceFlowBlock *target_block, SdsExpression *statement_tree, int split_effects)
{
  SdsExpression *negated_test;
  SdsExpression *then_statement;
  SdsExpression *else_statement;
  int false_jump;
  SdsTypeHeader value_type;
  int end_jump;
  SdsExpression *conditional_value;
  SdsExpression *split_off_effects;
  int opcode;
  SdsAction *appended_action;
  SdsSourceFlowBlock **block_slot;

  if ( target_block == current_block )
    block_slot = &current_block;
  else
    block_slot = &target_block;
  appended_action = 0;
  if ( !statement_tree )
    return appended_action;
  if ( compiler_options.dump_expression_rewrites )
  {
    lib_printf(str_presented_to_bb_aen_blk);
    dump_expression_node((int)statement_tree);
  }
  opcode = (char)statement_tree->opcode;
  if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    if ( target_block != current_block )
      ccm_template_error(str_bb_aen_blk);
    conditional_statement_value((int)statement_tree);
    return 0;
  }
  split_off_effects = 0;
  if ( split_effects && remove_sides(&statement_tree->type_header, &split_off_effects, 4, 0) )
    eval_en(statement_tree);
  statement_tree = effects_of((int)statement_tree);
  if ( statement_tree )
    statement_tree = hoist_comma_effects(block_slot, statement_tree, EXPR_VOID);
  if ( statement_tree
    && split_off_effects
    && statement_tree->opcode == EXPR_INDIRECTION
    && ispvol((SdsTypeHeader *)statement_tree->value_or_left)
    && !has_side_effects(statement_tree->value_or_left)
    && count_expression_occurrences(split_off_effects, (int)statement_tree) )
  {
    statement_tree = 0;
  }
  if ( statement_tree )
  {
    opcode = (char)statement_tree->opcode;
    if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
    {
      if ( *block_slot != current_block )
        ccm_template_error(str_bb_aen_blk2);
      if ( split_off_effects )
        ccm_template_error(str_bb_aen_blk_bad_side);
      conditional_statement_value((int)statement_tree);
      return 0;
    }
    if ( opcode == EXPR_PUSH_ARGUMENT )
    {
      conditional_value = (SdsExpression *)statement_tree->value_or_left;
      opcode = (signed char)conditional_value->opcode;
      if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
      {
        if ( target_block != current_block )
          ccm_template_error(str_bb_aen_blk_2);
        if ( split_off_effects )
          ccm_template_error(str_bb_aen_blk_2_bad_side);
        value_type = statement_tree->type_header;
        negated_test = make_logical_not((SdsExpression *)conditional_value->value_or_left);
        false_jump = bb_ebcc((int)negated_test);
        bb_beg();
        then_statement = make_unary_node(EXPR_PUSH_ARGUMENT, conditional_value->high_word_or_right, (unsigned int *)&value_type);
        add_statement_expression((int)then_statement);
        end_jump = ccm1q_record_existing((int)current_block);
        bb_beg();
        set_jump_target(false_jump, (int)current_block);
        else_statement = make_unary_node(EXPR_PUSH_ARGUMENT, conditional_value->flags_or_third, (unsigned int *)&value_type);
        add_statement_expression((int)else_statement);
        bb_beg();
        set_jump_target(end_jump, (int)current_block);
        return 0;
      }
    }
    appended_action = bb_iexp((unsigned int *)*block_slot, (int)statement_tree);
  }
  if ( split_off_effects )
    return bb_aen_blk(*block_slot, split_off_effects, 1);
  return appended_action;
}
