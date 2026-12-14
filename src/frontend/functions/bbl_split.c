#include "compiler_abi.h"
#include "driver_streams.h"
#include "flow_blocks.h"
#include "flow_split.h"
#include "options_file.h"

int lib_printf(const char *const format, ...);
extern char str_bbl_split_bn[];
extern FILE debug_output_file;
extern char str_an[];
extern char bbl_split_trace_end[];

SdsSourceFlowBlock *bbl_split(SdsSourceFlowBlock *original_block, SdsAction *first_moved_action)
{
  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_bbl_split_bn);
    print_debug_address(&debug_output_file, original_block);
    lib_printf(str_an);
    print_debug_address(&debug_output_file, first_moved_action);
    lib_printf(bbl_split_trace_end);
  }

  SdsSourceFlowBlock *split_block = begin_successor_block(original_block);
  split_block->flags = SDS_BLOCK_ENDED | SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
  move_block_tail(original_block, split_block, first_moved_action, split_block->first_action);
  rebuild_block_items(original_block);
  rebuild_block_items(split_block);
  refresh_block_code_flag(original_block);
  refresh_block_code_flag(split_block);
  return split_block;
}
