#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern int current_block;
extern int lib_printf(const char *const Format, ...);
extern char str_presented_to_bb_aen_blk[];
extern int __cdecl dump_expression_node(int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_bb_aen_blk[];
extern void __cdecl conditional_statement_value(int);
extern int __cdecl eval_en(ccm1q_expression_view *destination);
extern int __cdecl remove_sides(SdsTypeHeader *, SdsExpression **, int, int);
extern SdsExpression *__cdecl effects_of(int);
extern int __cdecl hoist_comma_effects(int *, int, int);
extern int __cdecl ispvol(SdsTypeHeader *source);
extern int __cdecl has_side_effects(int);
extern int __cdecl count_expression_occurrences(SdsExpression *node, int);
extern char str_bb_aen_blk2[];
extern char str_bb_aen_blk_bad_side[];
extern char str_bb_aen_blk_2[];
extern char str_bb_aen_blk_2_bad_side[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_logical_not(SdsExpression *);
extern int __cdecl bb_ebcc(int);
extern int bb_beg();
extern SdsExpression *__cdecl make_unary_node(unsigned char, unsigned int, unsigned int *);
extern SdsAction *__cdecl add_statement_expression(int);
extern int __cdecl ccm1q_record_existing(int);
extern void __cdecl set_jump_target(int, int);
extern SdsAction *__cdecl bb_iexp(unsigned int *, int);
SdsAction *__cdecl bb_aen_blk(int target_block, SdsExpression *statement_tree, int split_effects);

SdsAction *__cdecl bb_aen_blk(int target_block, SdsExpression *statement_tree, int split_effects)
{
  SdsExpression *negated_test;
  SdsExpression *then_statement;
  SdsExpression *else_statement;
  int false_jump;
  unsigned int value_type[2];
  int end_jump;
  unsigned int conditional_value;
  SdsExpression *split_off_effects;
  int opcode;
  SdsAction *appended_action;
  int *block_slot;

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
    eval_en((ccm1q_expression_view *)statement_tree);
  statement_tree = effects_of((int)statement_tree);
  if ( statement_tree )
    statement_tree = (SdsExpression *)hoist_comma_effects(block_slot, (int)statement_tree, 4);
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
      conditional_value = statement_tree->value_or_left;
      opcode = *(char *)(conditional_value + 10);
      if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
      {
        if ( target_block != current_block )
          ccm_template_error(str_bb_aen_blk_2);
        if ( split_off_effects )
          ccm_template_error(str_bb_aen_blk_2_bad_side);
        copy_words8(value_type, statement_tree);
        negated_test = make_logical_not(*(SdsExpression **)(conditional_value + 28));
        false_jump = bb_ebcc((int)negated_test);
        bb_beg();
        then_statement = make_unary_node(EXPR_PUSH_ARGUMENT, *(unsigned int *)(conditional_value + 32), value_type);
        add_statement_expression((int)then_statement);
        end_jump = ccm1q_record_existing(current_block);
        bb_beg();
        set_jump_target(false_jump, current_block);
        else_statement = make_unary_node(EXPR_PUSH_ARGUMENT, *(unsigned int *)(conditional_value + 36), value_type);
        add_statement_expression((int)else_statement);
        bb_beg();
        set_jump_target(end_jump, current_block);
        return 0;
      }
    }
    appended_action = bb_iexp((unsigned int *)*block_slot, (int)statement_tree);
  }
  if ( split_off_effects )
    return bb_aen_blk(*block_slot, (int)split_off_effects, 1);
  return appended_action;
}
