#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_bbl_beg_bn[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char bbl_beg_trace_end[];
extern int current_block;
extern int bb_beg();
int __cdecl bbl_beg(int predecessor_block);

int __cdecl bbl_beg(int predecessor_block)
{
  int result;
  int saved_current_block;

  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_bbl_beg_bn);
    print_hex_word(&debug_output_file, predecessor_block);
    lib_printf(bbl_beg_trace_end);
  }
  saved_current_block = current_block;
  current_block = predecessor_block;
  result = bb_beg();
  current_block = saved_current_block;
  *(unsigned int *)(result + 4) |= 8u;
  return result;
}
