/* DB/DW/DL directive for sizes 1/2/4 to asm_output */
#include "compiler_abi.h"
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char *dc_b_directive;
extern FILE *asm_output;
extern char *dc_w_directive;
extern char *dc_l_directive;
extern int __cdecl check_output_stream(int);
int __cdecl put_data_directive(int size_bytes);

int __cdecl put_data_directive(int size_bytes)
{
  switch ( size_bytes )
  {
    case 1:
      lib_fputs(dc_b_directive, asm_output);
      break;
    case 2:
      lib_fputs(dc_w_directive, asm_output);
      break;
    case 4:
      lib_fputs(dc_l_directive, asm_output);
      break;
  }
  return check_output_stream((int)asm_output);
}
