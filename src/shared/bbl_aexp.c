#include "compiler_abi.h"
#include "ir_action_codes.h"
#include "options_file.h"

void reset_expression_rewrite_state(int);
int lib_printf(const char *const Format, ...);
extern char str_bbl_aexp_bn[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_en_3[];
extern char bbl_aexp_trace_end[];
int dump_expression_node(int);
extern int current_block;
SdsAction *bb_aen_blk(int, SdsExpression *, int);
int ccm_template_error(char *Source);
extern char str_bbl_aexp[];
int bbl_aexp(int target_block, SdsExpression *statement_tree)
{
  int saved_block;
  int block_after;

  reset_expression_rewrite_state((int)statement_tree);
  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_bbl_aexp_bn);
    print_hex_word(&debug_output_file, target_block);
    lib_printf(str_en_3);
    print_hex_word(&debug_output_file, (int)statement_tree);
    lib_printf(bbl_aexp_trace_end);
    dump_expression_node((int)statement_tree);
  }
  if ( ((const SdsSourceFlowBlock *)target_block)->branch_kind == SDS_BRANCH_FALL_THROUGH )
  {
    saved_block = current_block;
    current_block = target_block;
    bb_aen_blk(target_block, statement_tree, 0);
    block_after = current_block;
    current_block = saved_block;
  }
  else
  {
    ccm_template_error(str_bbl_aexp);
  }
  return block_after;
}
