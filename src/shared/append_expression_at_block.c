#include "compiler_abi.h"
#include "expression_operands.h"
#include "driver_diagnostics.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"
#include "options_file.h"

int lib_printf(const char *const Format, ...);
extern char str_bbl_aexp_bn[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_en_3[];
extern char bbl_aexp_trace_end[];
int dump_expression_node(int);
extern char str_bbl_aexp[];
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
