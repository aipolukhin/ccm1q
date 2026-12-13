#include "compiler_abi.h"
#include "options_file.h"
extern void reset_expression_rewrite_state(int);
extern int lib_printf(const char *const Format, ...);
extern char str_bbl_ebcc_bn[];
extern int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_en[];
extern char bbl_ebcc_trace_end[];
extern int dump_expression_node(int);
extern int current_block;
extern int bb_ebcc(ccm1q_expression_view *);
extern int ccm_template_error(char *Source);
extern char str_bbl_ebcc[];
int bbl_ebcc(int branch_block, ccm1q_expression_view *condition, unsigned int *block_after)
{
  int saved_block;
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
  if ( *(unsigned char *)(branch_block + 36) == 1 )
  {
    saved_block = current_block;
    current_block = branch_block;
    true_jump = bb_ebcc(condition);
    *block_after = current_block;
    current_block = saved_block;
  }
  else
  {
    ccm_template_error(str_bbl_ebcc);
  }
  return true_jump;
}
