/* Append actions and branches to an explicit block. */
#include "compiler_abi.h"
#include "flow_blocks.h"
#include "options_file.h"
#include "ir_action_codes.h"
#include "expression_operands.h"
#include "driver_diagnostics.h"
#include "ir_actions.h"

int lib_printf(const char *const Format, ...);
extern char str_bbl_beg_bn[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char bbl_beg_trace_end[];
extern char str_bbl_aexp_bn[];
extern char str_en_3[];
extern char bbl_aexp_trace_end[];
int dump_expression_node(int);
extern char str_bbl_aexp[];
extern char str_bbl_ebcc_bn[];
extern char str_en[];
extern char bbl_ebcc_trace_end[];
extern char str_bbl_ebcc[];

SdsSourceFlowBlock *begin_successor_block(SdsSourceFlowBlock *predecessor_block)
{
  SdsSourceFlowBlock *result;
  SdsSourceFlowBlock *saved_current_block;

  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_bbl_beg_bn);
    print_hex_word(&debug_output_file, (int)predecessor_block);
    lib_printf(bbl_beg_trace_end);
  }
  saved_current_block = current_block;
  current_block = predecessor_block;
  result = begin_flow_block();
  current_block = saved_current_block;
  result->flags |= SDS_BLOCK_ENDED;
  return result;
}

SdsSourceFlowBlock *append_expression_at_block(SdsSourceFlowBlock *target_block, SdsExpression *statement_tree)
{
  SdsSourceFlowBlock *saved_block;
  SdsSourceFlowBlock *block_after;

  reset_expression_rewrite_state(statement_tree);
  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_bbl_aexp_bn);
    print_hex_word(&debug_output_file, (int)target_block);
    lib_printf(str_en_3);
    print_hex_word(&debug_output_file, (int)statement_tree);
    lib_printf(bbl_aexp_trace_end);
    dump_expression_node((int)statement_tree);
  }
  if ( target_block->branch_kind == SDS_BRANCH_FALL_THROUGH )
  {
    saved_block = current_block;
    current_block = target_block;
    bb_aen_blk(current_block, statement_tree, 0);
    block_after = current_block;
    current_block = saved_block;
  }
  else
  {
    report_internal_error(str_bbl_aexp);
  }
  return block_after;
}

SdsSourceFlowBlock *end_branch_at_block(SdsSourceFlowBlock *branch_block, SdsExpression *condition,
                                 SdsSourceFlowBlock **block_after)
{
  SdsSourceFlowBlock *saved_block;
  SdsSourceFlowBlock *true_jump;

  reset_expression_rewrite_state(condition);
  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_bbl_ebcc_bn);
    print_hex_word(&debug_output_file, (int)branch_block);
    lib_printf(str_en);
    print_hex_word(&debug_output_file, (int)condition);
    lib_printf(bbl_ebcc_trace_end);
    dump_expression_node((int)condition);
  }
  if ( branch_block->branch_kind == SDS_BRANCH_FALL_THROUGH )
  {
    saved_block = current_block;
    current_block = branch_block;
    true_jump = end_block_with_condition(condition);
    *block_after = current_block;
    current_block = saved_block;
  }
  else
  {
    report_internal_error(str_bbl_ebcc);
  }
  return true_jump;
}

void conditional_statement_value(const SdsExpression *conditional)
{
  SdsExpression *negated_test;
  SdsSourceFlowBlock *false_jump;
  SdsSourceFlowBlock *end_jump;

  negated_test = make_logical_not(conditional->left_operand);
  false_jump = end_block_with_condition(negated_test);
  begin_flow_block();
  add_statement_expression(conditional->right_operand);
  end_jump = end_block_with_pending_jump(current_block);
  begin_flow_block();
  set_jump_target(false_jump, current_block);
  add_statement_expression(conditional->third_operand);
  begin_flow_block();
  set_jump_target(end_jump, current_block);
}
