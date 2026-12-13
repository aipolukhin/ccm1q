#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_bbl_split_bn[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_an[];
extern char bbl_split_trace_end[];
extern int __cdecl bbl_beg(int);
extern int *__cdecl rebuild_block_items(unsigned int *original_block);
extern int __cdecl bbc_hascode(int original_block);
int __cdecl bbl_split(int original_block, int first_moved_action);

int __cdecl bbl_split(int original_block, int first_moved_action)
{
  unsigned int *last_kept_action;
  int split_block;
  int original_tail;
  int replacement_tail;

  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_bbl_split_bn);
    print_hex_word(&debug_output_file, original_block);
    lib_printf(str_an);
    print_hex_word(&debug_output_file, first_moved_action);
    lib_printf(bbl_split_trace_end);
  }
  split_block = bbl_beg(original_block);
  *(unsigned int *)(split_block + 4) = 10;
  last_kept_action = *(unsigned int **)(first_moved_action + 4);
  replacement_tail = *(unsigned int *)(split_block + 16);
  original_tail = *(unsigned int *)(original_block + 20);
  if ( last_kept_action )
    *last_kept_action = replacement_tail;
  else
    *(unsigned int *)(original_block + 16) = replacement_tail;
  *(unsigned int *)(replacement_tail + 4) = last_kept_action;
  *(unsigned int *)(first_moved_action + 4) = 0;
  *(unsigned int *)(split_block + 16) = first_moved_action;
  *(unsigned int *)(split_block + 20) = original_tail;
  *(unsigned int *)(original_block + 20) = replacement_tail;
  *(unsigned char *)(split_block + 36) = *(unsigned char *)(original_block + 36);
  *(unsigned char *)(original_block + 36) = 1;
  *(unsigned int *)(split_block + 40) = *(unsigned int *)(original_block + 40);
  *(unsigned int *)(split_block + 44) = *(unsigned int *)(original_block + 44);
  *(unsigned int *)(split_block + 48) = *(unsigned int *)(original_block + 48);
  *(unsigned int *)(split_block + 52) = *(unsigned int *)(original_block + 52);
  rebuild_block_items((unsigned int *)original_block);
  rebuild_block_items((unsigned int *)split_block);
  bbc_hascode(original_block);
  bbc_hascode(split_block);
  return split_block;
}
