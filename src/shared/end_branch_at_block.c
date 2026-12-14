#include "compiler_abi.h"
#include "expression_operands.h"
#include "driver_diagnostics.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"
#include "options_file.h"

int lib_printf(const char *const Format, ...);
extern char str_bbl_ebcc_bn[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_en[];
extern char bbl_ebcc_trace_end[];
int dump_expression_node(int);
extern char str_bbl_ebcc[];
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
