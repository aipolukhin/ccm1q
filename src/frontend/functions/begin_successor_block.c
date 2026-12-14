#include "compiler_abi.h"
#include "flow_blocks.h"
#include "options_file.h"
#include "ir_action_codes.h"

int lib_printf(const char *const Format, ...);
extern char str_bbl_beg_bn[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char bbl_beg_trace_end[];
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
