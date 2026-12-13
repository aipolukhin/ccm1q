#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl ccm1q_record_existing(int jump_block);
extern unsigned int __cdecl allocate_block_part_cell(int);
int __cdecl close_with_labelled_jump(int jump_block, int label_symbol);

int __cdecl close_with_labelled_jump(int jump_block, int label_symbol)
{
  int result;
  unsigned int *label_entry;

  ccm1q_record_existing(jump_block);
  result = compiler_options.emit_debug_info;
  if ( compiler_options.emit_debug_info )
  {
    result = compiler_options.limit_debug_info;
    if ( !compiler_options.limit_debug_info )
    {
      label_entry = *(unsigned int **)allocate_block_part_cell(jump_block + 44);
      *label_entry = 0;
      label_entry[1] = label_symbol;
      return label_symbol;
    }
  }
  return result;
}
