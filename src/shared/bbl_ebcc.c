#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"
#include "options_file.h"

void reset_expression_rewrite_state(int);
int lib_printf(const char *const Format, ...);
extern char str_bbl_ebcc_bn[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_en[];
extern char bbl_ebcc_trace_end[];
int dump_expression_node(int);
int bb_ebcc(ccm1q_expression_view *);
int ccm_template_error(char *Source);
extern char str_bbl_ebcc[];
int bbl_ebcc(int branch_block, ccm1q_expression_view *condition, unsigned int *block_after)
{
  SdsSourceFlowBlock *saved_block;
  int true_jump;

  reset_expression_rewrite_state((int)condition);
  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_bbl_ebcc_bn);
    print_hex_word(&debug_output_file, branch_block);
    lib_printf(str_en);
    print_hex_word(&debug_output_file, (int)condition);
    lib_printf(bbl_ebcc_trace_end);
    dump_expression_node((int)condition);
  }
  if ( ((const SdsSourceFlowBlock *)branch_block)->branch_kind == SDS_BRANCH_FALL_THROUGH )
  {
    saved_block = current_block;
    current_block = (SdsSourceFlowBlock *)branch_block;
    true_jump = bb_ebcc(condition);
    *block_after = (int)current_block;
    current_block = saved_block;
  }
  else
  {
    ccm_template_error(str_bbl_ebcc);
  }
  return true_jump;
}
