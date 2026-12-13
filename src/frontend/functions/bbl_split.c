#include "compiler_abi.h"
#include "flow_split.h"
#include "options_file.h"

int lib_printf(const char *const format, ...);
extern char str_bbl_split_bn[];
int print_hex_word(FILE *stream, int);
extern FILE debug_output_file;
extern char str_an[];
extern char bbl_split_trace_end[];
int bbl_beg(int);
int *rebuild_block_items(unsigned int *block);
int bbc_hascode(int block);

SdsSourceFlowBlock *bbl_split(SdsSourceFlowBlock *original_block, SdsAction *first_moved_action)
{
  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_bbl_split_bn);
    print_hex_word(&debug_output_file, (int)original_block);
    lib_printf(str_an);
    print_hex_word(&debug_output_file, (int)first_moved_action);
    lib_printf(bbl_split_trace_end);
  }

  SdsSourceFlowBlock *split_block = (SdsSourceFlowBlock *)bbl_beg((int)original_block);
  split_block->flags = SDS_BLOCK_ENDED | SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
  move_block_tail(original_block, split_block, first_moved_action, split_block->first_action);
  rebuild_block_items((unsigned int *)original_block);
  rebuild_block_items((unsigned int *)split_block);
  bbc_hascode((int)original_block);
  bbc_hascode((int)split_block);
  return split_block;
}
